#pragma once

#include "domain/DomainTypes.h"
#include <memory>
#include <string>
#include <vector>

namespace vkr::domain {
class Customer;
class SupportEngineer;
class Ticket;
class ITicketObserver;
} // namespace vkr::domain

namespace vkr::services {

class ITicketRepository;
class IAssignmentStrategy;

/**
 * @brief Прикладной сервис управления заявками службы технической поддержки.
 *
 * Зависит только от абстракций (ITicketRepository, IAssignmentStrategy, ITicketObserver),
 * реализуя принцип инверсии зависимостей (DIP).
 */
class SupportDeskService final {
private:
    std::shared_ptr<ITicketRepository> repository;
    std::shared_ptr<IAssignmentStrategy> assignmentStrategy;
    std::vector<std::shared_ptr<domain::SupportEngineer>> engineers;
    std::vector<std::shared_ptr<domain::ITicketObserver>> defaultObservers;
    int nextTicketId = 101;

    std::shared_ptr<domain::Ticket> requireTicket(int ticketId) const;

public:
    SupportDeskService(std::shared_ptr<ITicketRepository> repository,
                       std::shared_ptr<IAssignmentStrategy> assignmentStrategy);

    void registerEngineer(std::shared_ptr<domain::SupportEngineer> engineer);
    void registerObserver(std::shared_ptr<domain::ITicketObserver> observer);
    void setAssignmentStrategy(std::shared_ptr<IAssignmentStrategy> strategy);

    std::shared_ptr<domain::Ticket> createTicket(
        const std::string& title,
        const std::string& description,
        domain::TicketPriority priority,
        domain::TicketCategory category,
        std::shared_ptr<const domain::Customer> author);

    std::shared_ptr<domain::SupportEngineer> autoAssignTicket(int ticketId);
    void assignTicketManually(int ticketId, std::shared_ptr<domain::SupportEngineer> engineer);
    void resolveTicket(int ticketId, const std::string& resolutionNote);
    void closeTicket(int ticketId);
    void reopenTicket(int ticketId, const std::string& reason);

    std::shared_ptr<domain::Ticket> getTicket(int ticketId) const;
    std::vector<std::shared_ptr<domain::Ticket>> getAllTickets() const;
    std::vector<std::shared_ptr<domain::Ticket>> getTicketsByStatus(domain::TicketStatus status) const;
    const std::vector<std::shared_ptr<domain::SupportEngineer>>& getEngineers() const noexcept;
};

} // namespace vkr::services
