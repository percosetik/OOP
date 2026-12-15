#pragma once

#include "domain/DomainTypes.h"
#include <memory>
#include <string>
#include <vector>

namespace vkr::domain {

class Customer;
class SupportEngineer;
class User;
class ITicketState;
class ITicketObserver;
class TicketStateBase;

/**
 * @brief Сущность заявки службы технической поддержки.
 *
 * Управляет жизненным циклом через паттерн State, уведомлениями через Observer
 * и строго типизирует автора обращения (Customer) и исполнителя (SupportEngineer).
 */
class Ticket final {
    friend class TicketStateBase;

private:
    int id;
    std::string title;
    std::string description;
    TicketPriority priority;
    TicketCategory category;
    std::string createdAt;
    std::string resolutionNote;

    std::shared_ptr<const Customer> author;
    std::shared_ptr<SupportEngineer> assignee;
    std::unique_ptr<ITicketState> state;
    std::vector<TicketComment> comments;
    std::vector<std::shared_ptr<ITicketObserver>> observers;

    void setStateInternal(std::unique_ptr<ITicketState> nextState);
    void setAssigneeInternal(std::shared_ptr<SupportEngineer> newAssignee);
    void setResolutionNoteInternal(std::string note);
    void appendCommentInternal(TicketComment comment);

    void notifyAssigned(const SupportEngineer& engineer) const;
    void notifyStatusChanged(TicketStatus oldStatus, TicketStatus newStatus) const;

public:
    Ticket(int id,
           std::string title,
           std::string description,
           TicketPriority priority,
           TicketCategory category,
           std::shared_ptr<const Customer> author);
    ~Ticket();

    Ticket(const Ticket&) = delete;
    Ticket& operator=(const Ticket&) = delete;

    int getId() const noexcept;
    const std::string& getTitle() const noexcept;
    const std::string& getDescription() const noexcept;
    TicketPriority getPriority() const noexcept;
    TicketCategory getCategory() const noexcept;
    TicketStatus getStatus() const noexcept;
    std::string getStatusName() const;
    const std::string& getCreatedAt() const noexcept;
    const std::string& getResolutionNote() const noexcept;

    std::shared_ptr<const Customer> getAuthor() const noexcept;
    std::shared_ptr<SupportEngineer> getAssignee() const noexcept;
    const std::vector<TicketComment>& getComments() const noexcept;

    void attachObserver(std::shared_ptr<ITicketObserver> observer);
    void detachObserver(const std::shared_ptr<ITicketObserver>& observer);
    void notifyCreated() const;

    void assignEngineer(std::shared_ptr<SupportEngineer> engineer);
    void resolve(const std::string& note);
    void close();
    void reopen(const std::string& reason);
    void addComment(const User& commenter, const std::string& text);
};

} // namespace vkr::domain
