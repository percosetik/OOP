#pragma once

#include "domain/DomainTypes.h"

namespace vkr::domain {

class Ticket;
class SupportEngineer;

/**
 * @brief Интерфейс наблюдателя за событиями жизненного цикла заявки (паттерн Observer).
 */
class ITicketObserver {
public:
    virtual ~ITicketObserver() = default;

    virtual void onTicketCreated(const Ticket& ticket) = 0;
    virtual void onTicketAssigned(const Ticket& ticket, const SupportEngineer& engineer) = 0;
    virtual void onTicketStatusChanged(const Ticket& ticket,
                                       TicketStatus oldStatus,
                                       TicketStatus newStatus) = 0;
};

} // namespace vkr::domain
