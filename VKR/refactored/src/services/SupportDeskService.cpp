#include "services/SupportDeskService.h"
#include "domain/Customer.h"
#include "domain/ITicketObserver.h"
#include "domain/SupportEngineer.h"
#include "domain/Ticket.h"
#include "services/IAssignmentStrategy.h"
#include "services/ITicketRepository.h"
#include <stdexcept>
#include <utility>

namespace vkr::services {

SupportDeskService::SupportDeskService(std::shared_ptr<ITicketRepository> repository,
                                       std::shared_ptr<IAssignmentStrategy> assignmentStrategy)
    : repository(std::move(repository)),
      assignmentStrategy(std::move(assignmentStrategy)) {
    if (!this->repository) {
        throw std::invalid_argument("Репозиторий заявок не может быть nullptr");
    }
    if (!this->assignmentStrategy) {
        throw std::invalid_argument("Стратегия назначения не может быть nullptr");
    }
}

std::shared_ptr<domain::Ticket> SupportDeskService::requireTicket(int ticketId) const {
    auto ticket = repository->findById(ticketId);
    if (!ticket) {
        throw std::out_of_range("Заявка #" + std::to_string(ticketId) + " не найдена");
    }
    return ticket;
}

void SupportDeskService::registerEngineer(std::shared_ptr<domain::SupportEngineer> engineer) {
    if (!engineer) {
        throw std::invalid_argument("Нельзя зарегистрировать пустого инженера (nullptr)");
    }
    for (const auto& existing : engineers) {
        if (existing->getId() == engineer->getId()) {
            throw std::invalid_argument("Инженер с таким ID уже зарегистрирован");
        }
    }
    engineers.push_back(std::move(engineer));
}

void SupportDeskService::registerObserver(std::shared_ptr<domain::ITicketObserver> observer) {
    if (observer) {
        defaultObservers.push_back(std::move(observer));
    }
}

void SupportDeskService::setAssignmentStrategy(std::shared_ptr<IAssignmentStrategy> strategy) {
    if (!strategy) {
        throw std::invalid_argument("Стратегия назначения не может быть nullptr");
    }
    assignmentStrategy = std::move(strategy);
}

std::shared_ptr<domain::Ticket> SupportDeskService::createTicket(
    const std::string& title,
    const std::string& description,
    domain::TicketPriority priority,
    domain::TicketCategory category,
    std::shared_ptr<const domain::Customer> author) {
    const int id = nextTicketId++;
    auto ticket = std::make_shared<domain::Ticket>(
        id, title, description, priority, category, std::move(author));

    for (const auto& observer : defaultObservers) {
        ticket->attachObserver(observer);
    }
    repository->save(ticket);
    ticket->notifyCreated();
    return ticket;
}

std::shared_ptr<domain::SupportEngineer> SupportDeskService::autoAssignTicket(int ticketId) {
    auto ticket = requireTicket(ticketId);
    auto engineer = assignmentStrategy->selectEngineer(*ticket, engineers);
    if (!engineer) {
        throw std::runtime_error("Нет доступных инженеров для назначения заявки");
    }
    ticket->assignEngineer(engineer);
    return engineer;
}

void SupportDeskService::assignTicketManually(int ticketId,
                                              std::shared_ptr<domain::SupportEngineer> engineer) {
    requireTicket(ticketId)->assignEngineer(std::move(engineer));
}

void SupportDeskService::resolveTicket(int ticketId, const std::string& resolutionNote) {
    requireTicket(ticketId)->resolve(resolutionNote);
}

void SupportDeskService::closeTicket(int ticketId) {
    requireTicket(ticketId)->close();
}

void SupportDeskService::reopenTicket(int ticketId, const std::string& reason) {
    requireTicket(ticketId)->reopen(reason);
}

std::shared_ptr<domain::Ticket> SupportDeskService::getTicket(int ticketId) const {
    return repository->findById(ticketId);
}

std::vector<std::shared_ptr<domain::Ticket>> SupportDeskService::getAllTickets() const {
    return repository->findAll();
}

std::vector<std::shared_ptr<domain::Ticket>> SupportDeskService::getTicketsByStatus(
    domain::TicketStatus status) const {
    return repository->findByStatus(status);
}

const std::vector<std::shared_ptr<domain::SupportEngineer>>& SupportDeskService::getEngineers()
    const noexcept {
    return engineers;
}

} // namespace vkr::services
