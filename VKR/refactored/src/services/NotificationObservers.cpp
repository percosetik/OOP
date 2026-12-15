#include "services/NotificationObservers.h"
#include "domain/Customer.h"
#include "domain/SupportEngineer.h"
#include "domain/Ticket.h"
#include <ostream>

namespace vkr::services {

// --- EmailNotificationObserver ---

EmailNotificationObserver::EmailNotificationObserver(std::ostream* outputStream)
    : outputStream(outputStream) {}

void EmailNotificationObserver::emit(const std::string& message) {
    notifications.push_back(message);
    if (outputStream) {
        *outputStream << "[EMAIL] " << message << "\n";
    }
}

void EmailNotificationObserver::onTicketCreated(const domain::Ticket& ticket) {
    emit("Кому: " + ticket.getAuthor()->getEmail() +
         " | Заявка #" + std::to_string(ticket.getId()) +
         " («" + ticket.getTitle() + "») зарегистрирована.");
}

void EmailNotificationObserver::onTicketAssigned(const domain::Ticket& ticket,
                                                 const domain::SupportEngineer& engineer) {
    emit("Кому: " + engineer.getEmail() +
         " | Вам назначена заявка #" + std::to_string(ticket.getId()) +
         " («" + ticket.getTitle() + "», приоритет: " +
         domain::toString(ticket.getPriority()) + ").");
}

void EmailNotificationObserver::onTicketStatusChanged(const domain::Ticket& ticket,
                                                      domain::TicketStatus oldStatus,
                                                      domain::TicketStatus newStatus) {
    emit("Кому: " + ticket.getAuthor()->getEmail() +
         " | Статус заявки #" + std::to_string(ticket.getId()) +
         " изменён: " + domain::toString(oldStatus) +
         " -> " + domain::toString(newStatus) + ".");
}

const std::vector<std::string>& EmailNotificationObserver::getNotifications() const noexcept {
    return notifications;
}

// --- AuditLogObserver ---

AuditLogObserver::AuditLogObserver(std::ostream* outputStream)
    : outputStream(outputStream) {}

void AuditLogObserver::appendEntry(const std::string& entry) {
    const std::string stamped = "[" + domain::currentTimestamp() + "] " + entry;
    entries.push_back(stamped);
    if (outputStream) {
        *outputStream << "[AUDIT] " << stamped << "\n";
    }
}

void AuditLogObserver::onTicketCreated(const domain::Ticket& ticket) {
    appendEntry("Создана заявка #" + std::to_string(ticket.getId()) +
                " автором " + ticket.getAuthor()->getName());
}

void AuditLogObserver::onTicketAssigned(const domain::Ticket& ticket,
                                        const domain::SupportEngineer& engineer) {
    appendEntry("Заявка #" + std::to_string(ticket.getId()) +
                " назначена на инженера " + engineer.getName() +
                " (" + engineer.getDepartment() + ")");
}

void AuditLogObserver::onTicketStatusChanged(const domain::Ticket& ticket,
                                             domain::TicketStatus oldStatus,
                                             domain::TicketStatus newStatus) {
    appendEntry("Заявка #" + std::to_string(ticket.getId()) +
                ": переход статуса " + domain::toString(oldStatus) +
                " -> " + domain::toString(newStatus));
}

const std::vector<std::string>& AuditLogObserver::getEntries() const noexcept {
    return entries;
}

} // namespace vkr::services
