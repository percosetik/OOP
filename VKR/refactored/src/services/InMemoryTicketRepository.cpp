#include "services/ITicketRepository.h"
#include "domain/Ticket.h"
#include <stdexcept>
#include <utility>

namespace vkr::services {

void InMemoryTicketRepository::save(std::shared_ptr<domain::Ticket> ticket) {
    if (!ticket) {
        throw std::invalid_argument("Нельзя сохранить пустую заявку (nullptr)");
    }
    const int id = ticket->getId();
    if (indexById.find(id) != indexById.end()) {
        throw std::invalid_argument("Заявка с таким ID уже существует в репозитории");
    }
    indexById.emplace(id, ticket);
    orderedTickets.push_back(std::move(ticket));
}

std::shared_ptr<domain::Ticket> InMemoryTicketRepository::findById(int id) const {
    const auto it = indexById.find(id);
    return it != indexById.end() ? it->second : nullptr;
}

std::vector<std::shared_ptr<domain::Ticket>> InMemoryTicketRepository::findAll() const {
    return orderedTickets;
}

std::vector<std::shared_ptr<domain::Ticket>> InMemoryTicketRepository::findByStatus(
    domain::TicketStatus status) const {
    std::vector<std::shared_ptr<domain::Ticket>> result;
    for (const auto& ticket : orderedTickets) {
        if (ticket->getStatus() == status) {
            result.push_back(ticket);
        }
    }
    return result;
}

} // namespace vkr::services
