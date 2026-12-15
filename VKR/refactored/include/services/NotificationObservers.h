#pragma once

#include "domain/ITicketObserver.h"
#include <iosfwd>
#include <string>
#include <vector>

namespace vkr::services {

/**
 * @brief Наблюдатель, имитирующий отправку email-уведомлений участникам заявки.
 */
class EmailNotificationObserver final : public domain::ITicketObserver {
private:
    std::vector<std::string> notifications;
    std::ostream* outputStream;

    void emit(const std::string& message);

public:
    explicit EmailNotificationObserver(std::ostream* outputStream = nullptr);

    void onTicketCreated(const domain::Ticket& ticket) override;
    void onTicketAssigned(const domain::Ticket& ticket,
                          const domain::SupportEngineer& engineer) override;
    void onTicketStatusChanged(const domain::Ticket& ticket,
                               domain::TicketStatus oldStatus,
                               domain::TicketStatus newStatus) override;

    const std::vector<std::string>& getNotifications() const noexcept;
};

/**
 * @brief Наблюдатель, фиксирующий историю изменений заявок в журнале аудита.
 */
class AuditLogObserver final : public domain::ITicketObserver {
private:
    std::vector<std::string> entries;
    std::ostream* outputStream;

    void appendEntry(const std::string& entry);

public:
    explicit AuditLogObserver(std::ostream* outputStream = nullptr);

    void onTicketCreated(const domain::Ticket& ticket) override;
    void onTicketAssigned(const domain::Ticket& ticket,
                          const domain::SupportEngineer& engineer) override;
    void onTicketStatusChanged(const domain::Ticket& ticket,
                               domain::TicketStatus oldStatus,
                               domain::TicketStatus newStatus) override;

    const std::vector<std::string>& getEntries() const noexcept;
};

} // namespace vkr::services
