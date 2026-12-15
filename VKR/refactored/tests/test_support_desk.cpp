#include "domain/Customer.h"
#include "domain/DomainTypes.h"
#include "domain/SupportEngineer.h"
#include "domain/Ticket.h"
#include "services/IAssignmentStrategy.h"
#include "services/ITicketRepository.h"
#include "services/NotificationObservers.h"
#include "services/SupportDeskService.h"
#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

using namespace vkr::domain;
using namespace vkr::services;

void testValidationAndInvariants() {
    auto author = std::make_shared<Customer>(1, "Иван", "ivan@corp.local", "ИТ");

    bool threwOnNullAuthor = false;
    try {
        Ticket bad(1, "Тема", "Описание", TicketPriority::Low, TicketCategory::Other, nullptr);
    } catch (const std::invalid_argument&) {
        threwOnNullAuthor = true;
    }
    assert(threwOnNullAuthor);

    bool threwOnInvalidEmail = false;
    try {
        Customer badEmail(2, "Пётр", "invalid-email", "Бухгалтерия");
    } catch (const std::invalid_argument&) {
        threwOnInvalidEmail = true;
    }
    assert(threwOnInvalidEmail);

    Ticket ok(10, "Сбой сети", "Нет доступа", TicketPriority::High, TicketCategory::Network, author);
    assert(ok.getStatus() == TicketStatus::New);
    assert(ok.getAssignee() == nullptr);
}

void testStateMachineTransitionsAndLoadTracking() {
    auto author = std::make_shared<Customer>(1, "Ольга", "olga@corp.local", "Кадры");
    auto eng1 = std::make_shared<SupportEngineer>(
        10, "Сергей", "sergey@corp.local", "Сети", TicketCategory::Network);
    auto eng2 = std::make_shared<SupportEngineer>(
        11, "Дмитрий", "dmitry@corp.local", "Сети", TicketCategory::Network);

    Ticket ticket(101, "VPN не работает", "Ошибка 720", TicketPriority::High,
                  TicketCategory::Network, author);

    // Нельзя назначить пустого исполнителя (nullptr) в статусе New
    bool threwNullAssigneeInNew = false;
    try {
        ticket.assignEngineer(nullptr);
    } catch (const std::invalid_argument&) {
        threwNullAssigneeInNew = true;
    }
    assert(threwNullAssigneeInNew);
    assert(ticket.getStatus() == TicketStatus::New);

    // Нельзя закрыть или решить заявку в статусе New
    bool threwCloseFromNew = false;
    try {
        ticket.close();
    } catch (const std::logic_error&) {
        threwCloseFromNew = true;
    }
    assert(threwCloseFromNew);

    bool threwResolveFromNew = false;
    try {
        ticket.resolve("Готово");
    } catch (const std::logic_error&) {
        threwResolveFromNew = true;
    }
    assert(threwResolveFromNew);

    // Назначение переводит в InProgress и увеличивает нагрузку
    ticket.assignEngineer(eng1);
    assert(ticket.getStatus() == TicketStatus::InProgress);
    assert(eng1->getActiveTicketsCount() == 1);

    // Нельзя назначить nullptr и в статусе InProgress
    bool threwNullAssigneeInProgress = false;
    try {
        ticket.assignEngineer(nullptr);
    } catch (const std::invalid_argument&) {
        threwNullAssigneeInProgress = true;
    }
    assert(threwNullAssigneeInProgress);
    assert(ticket.getAssignee()->getId() == eng1->getId());

    // Переназначение корректно обновляет нагрузку обоих инженеров
    ticket.assignEngineer(eng2);
    assert(eng1->getActiveTicketsCount() == 0);
    assert(eng2->getActiveTicketsCount() == 1);

    // Нельзя закрыть напрямую из InProgress
    bool threwCloseFromInProgress = false;
    try {
        ticket.close();
    } catch (const std::logic_error&) {
        threwCloseFromInProgress = true;
    }
    assert(threwCloseFromInProgress);

    // Решение освобождает нагрузку
    ticket.resolve("Перенастроен профиль VPN");
    assert(ticket.getStatus() == TicketStatus::Resolved);
    assert(eng2->getActiveTicketsCount() == 0);

    // Переоткрытие возвращает в InProgress и восстанавливает нагрузку
    ticket.reopen("Ошибка воспроизвелась на другом ПК");
    assert(ticket.getStatus() == TicketStatus::InProgress);
    assert(eng2->getActiveTicketsCount() == 1);

    // Завершение: Resolved -> Closed
    ticket.resolve("Обновлён драйвер");
    ticket.close();
    assert(ticket.getStatus() == TicketStatus::Closed);
    assert(eng2->getActiveTicketsCount() == 0);

    // Закрытую заявку нельзя переоткрыть ни через reopen(), ни через assignEngineer()
    bool threwReopenClosed = false;
    try {
        ticket.reopen("Повторно");
    } catch (const std::logic_error&) {
        threwReopenClosed = true;
    }
    assert(threwReopenClosed);

    bool threwAssignClosed = false;
    try {
        ticket.assignEngineer(eng1);
    } catch (const std::logic_error&) {
        threwAssignClosed = true;
    }
    assert(threwAssignClosed);
    assert(ticket.getStatus() == TicketStatus::Closed);
    assert(eng1->getActiveTicketsCount() == 0);
}

void testStrategiesObserversAndRepository() {
    auto repo = std::make_shared<InMemoryTicketRepository>();
    auto specStrategy = std::make_shared<SpecializationFirstStrategy>();
    SupportDeskService desk(repo, specStrategy);

    auto emailObs = std::make_shared<EmailNotificationObserver>();
    auto auditObs = std::make_shared<AuditLogObserver>();
    desk.registerObserver(emailObs);
    desk.registerObserver(auditObs);

    auto netEng = std::make_shared<SupportEngineer>(
        1, "Инженер Сеть", "net@corp.local", "Сети", TicketCategory::Network);
    auto swEng = std::make_shared<SupportEngineer>(
        2, "Инженер ПО", "sw@corp.local", "ПО", TicketCategory::Software);
    desk.registerEngineer(netEng);
    desk.registerEngineer(swEng);

    auto client = std::make_shared<Customer>(100, "Алексей", "alex@corp.local", "Финансы");

    // 1) SpecializationFirst выбирает netEng для Network даже если у swEng нагрузка 0
    auto t1 = desk.createTicket("Коммутатор", "Нет линка", TicketPriority::High,
                                TicketCategory::Network, client);
    auto assigned1 = desk.autoAssignTicket(t1->getId());
    assert(assigned1->getId() == netEng->getId());
    assert(netEng->getActiveTicketsCount() == 1);
    assert(swEng->getActiveTicketsCount() == 0);

    // 2) Переключение на LeastLoaded выбирает swEng (нагрузка 0 < 1) даже для Network
    desk.setAssignmentStrategy(std::make_shared<LeastLoadedStrategy>());
    auto t2 = desk.createTicket("Маршрутизатор", "Потери пакетов", TicketPriority::Medium,
                                TicketCategory::Network, client);
    auto assigned2 = desk.autoAssignTicket(t2->getId());
    assert(assigned2->getId() == swEng->getId());

    // Проверяем работу репозитория и фильтров по статусу
    desk.resolveTicket(t1->getId(), "Заменён патч-корд");
    assert(desk.getAllTickets().size() == 2);
    assert(desk.getTicketsByStatus(TicketStatus::Resolved).size() == 1);
    assert(desk.getTicketsByStatus(TicketStatus::InProgress).size() == 1);

    // Проверяем Observer: на 2 созданные + 2 назначенные + 3 смены статуса = минимум 7 событий
    assert(auditObs->getEntries().size() == 7);
    assert(emailObs->getNotifications().size() == 7);
}

void testLiskovSubstitutionOnComments() {
    auto customer = std::make_shared<Customer>(1, "Клиент", "c@corp.local", "Маркетинг");
    auto engineer = std::make_shared<SupportEngineer>(
        2, "Инженер", "e@corp.local", "Поддержка", TicketCategory::Hardware);

    Ticket ticket(55, "Принтер", "Замятие бумаги", TicketPriority::Low,
                  TicketCategory::Hardware, customer);

    // Любой наследник User подставляется в addComment()
    ticket.addComment(*customer, "Ошибка на дисплее E02");
    ticket.addComment(*engineer, "Подойду через 10 минут");
    assert(ticket.getComments().size() == 2);
    assert(ticket.getComments()[0].authorRole == "Заявитель");
    assert(ticket.getComments()[1].authorRole == "Инженер поддержки");
}

} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    testValidationAndInvariants();
    testStateMachineTransitionsAndLoadTracking();
    testStrategiesObserversAndRepository();
    testLiskovSubstitutionOnComments();
    std::cout << "Все модульные тесты (4/4) успешно пройдены!\n";
    return 0;
}
