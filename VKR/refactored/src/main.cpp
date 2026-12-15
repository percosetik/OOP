#include "domain/Customer.h"
#include "domain/DomainTypes.h"
#include "domain/SupportEngineer.h"
#include "domain/Ticket.h"
#include "presentation/ConsoleTicketPrinter.h"
#include "services/IAssignmentStrategy.h"
#include "services/ITicketRepository.h"
#include "services/NotificationObservers.h"
#include "services/SupportDeskService.h"
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    using namespace vkr::domain;
    using namespace vkr::services;
    using namespace vkr::presentation;

    ConsoleTicketPrinter printer(std::cout);

    // 1. Создание участников (умные указатели вместо сырых указателей)
    auto client1 = std::make_shared<Customer>(
        1, "Иван Иванов", "ivanov@corp.local", "Бухгалтерия");
    auto client2 = std::make_shared<Customer>(
        2, "Мария Смирнова", "smirnova@corp.local", "Отдел продаж");

    auto netEngineer = std::make_shared<SupportEngineer>(
        10, "Пётр Петров", "petrov@corp.local",
        "Сетевая инфраструктура", TicketCategory::Network);
    auto swEngineer = std::make_shared<SupportEngineer>(
        11, "Анна Кузнецова", "kuznetsova@corp.local",
        "Сопровождение ПО", TicketCategory::Software);

    std::cout << "=== 1. Полиморфизм участников (User) ===\n";
    std::vector<std::shared_ptr<User>> users{client1, client2, netEngineer, swEngineer};
    printer.printUsers(users);

    // 2. Инициализация сервиса с внедрением зависимостей (DIP)
    auto repository = std::make_shared<InMemoryTicketRepository>();
    auto strategy = std::make_shared<SpecializationFirstStrategy>();
    SupportDeskService desk(repository, strategy);

    auto emailObserver = std::make_shared<EmailNotificationObserver>(&std::cout);
    auto auditObserver = std::make_shared<AuditLogObserver>(&std::cout);
    desk.registerObserver(emailObserver);
    desk.registerObserver(auditObserver);

    desk.registerEngineer(netEngineer);
    desk.registerEngineer(swEngineer);

    // 3. Создание заявок и автоназначение (Observer + Strategy + State)
    std::cout << "\n=== 2. Регистрация заявок и автоназначение ===\n";
    auto t1 = desk.createTicket(
        "Не работает доступ к сетевому диску",
        "При подключении сетевого диска Z возникает ошибка авторизации SMB.",
        TicketPriority::High,
        TicketCategory::Network,
        client1);

    auto t2 = desk.createTicket(
        "Ошибка обновления 1С",
        "После ночного обновления клиент 1С завершается с кодом ошибки 0x1A.",
        TicketPriority::Critical,
        TicketCategory::Software,
        client2);

    desk.autoAssignTicket(t1->getId());
    desk.autoAssignTicket(t2->getId());

    // 4. Проверка защиты от некорректных переходов (паттерн State)
    std::cout << "\n=== 3. Проверка инвариантов жизненного цикла (State) ===\n";
    auto t3 = desk.createTicket(
        "Сбой VPN",
        "Не устанавливается туннель из удалённого офиса.",
        TicketPriority::Medium,
        TicketCategory::Network,
        client1);

    try {
        t3->close(); // Попытка закрыть заявку в статусе "Новая"
    } catch (const std::logic_error& ex) {
        std::cout << "[Ожидаемый отказ State] " << ex.what() << "\n";
    }

    try {
        t3->assignEngineer(nullptr); // Попытка назначить пустого исполнителя
    } catch (const std::invalid_argument& ex) {
        std::cout << "[Ожидаемый отказ валидации] " << ex.what() << "\n";
    }

    // 5. Полный цикл обработки с переоткрытием и закрытием
    std::cout << "\n=== 4. Работа по заявке #101 (Решение -> Переоткрытие -> Закрытие) ===\n";
    t1->addComment(*netEngineer, "Проверил права доступа на контроллере домена, сбрасываю кэш Kerberos.");
    desk.resolveTicket(t1->getId(), "Обновлены права группы доступа и переподключён сетевой диск Z.");
    desk.reopenTicket(t1->getId(), "После перезагрузки ПК ошибка повторилась.");
    desk.resolveTicket(t1->getId(), "Исправлен скрипт автоподключения в групповой политике.");
    desk.closeTicket(t1->getId());

    try {
        desk.reopenTicket(t1->getId(), "Попытка переоткрыть закрытую заявку");
    } catch (const std::logic_error& ex) {
        std::cout << "[Ожидаемый отказ State] " << ex.what() << "\n";
    }

    try {
        desk.assignTicketManually(t1->getId(), netEngineer); // Попытка вернуть закрытую заявку в работу через назначение
    } catch (const std::logic_error& ex) {
        std::cout << "[Ожидаемый отказ State] " << ex.what() << "\n";
    }

    // 6. Смена стратегии распределения на лету (OCP / Strategy)
    std::cout << "\n=== 5. Смена стратегии на LeastLoadedStrategy ===\n";
    desk.setAssignmentStrategy(std::make_shared<LeastLoadedStrategy>());
    auto chosen = desk.autoAssignTicket(t3->getId());
    std::cout << "На заявку #" << t3->getId() << " назначен наименее загруженный инженер: "
              << chosen->getName() << "\n";

    std::cout << "\n=== 6. Итоговая карточка заявок ===\n";
    printer.printTicketList(desk.getAllTickets());

    std::cout << "Всего записей аудита: " << auditObserver->getEntries().size()
              << ", отправлено email: " << emailObserver->getNotifications().size() << "\n";

    return 0;
}
