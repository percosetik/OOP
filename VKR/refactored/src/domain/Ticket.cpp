#include "domain/Ticket.h"
#include "domain/Customer.h"
#include "domain/ITicketObserver.h"
#include "domain/ITicketState.h"
#include "domain/SupportEngineer.h"
#include "domain/User.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace vkr::domain {

Ticket::Ticket(int id,
               std::string title,
               std::string description,
               TicketPriority priority,
               TicketCategory category,
               std::shared_ptr<const Customer> author)
    : id(id),
      title(std::move(title)),
      description(std::move(description)),
      priority(priority),
      category(category),
      createdAt(currentTimestamp()),
      author(std::move(author)),
      state(std::make_unique<NewState>()) {
    if (this->id <= 0) {
        throw std::invalid_argument("Идентификатор заявки должен быть положительным");
    }
    if (this->title.empty()) {
        throw std::invalid_argument("Тема заявки не может быть пустой");
    }
    if (this->description.empty()) {
        throw std::invalid_argument("Описание проблемы не может быть пустым");
    }
    if (!this->author) {
        throw std::invalid_argument("Автор заявки (Customer) не может быть nullptr");
    }
}

Ticket::~Ticket() = default;

int Ticket::getId() const noexcept {
    return id;
}

const std::string& Ticket::getTitle() const noexcept {
    return title;
}

const std::string& Ticket::getDescription() const noexcept {
    return description;
}

TicketPriority Ticket::getPriority() const noexcept {
    return priority;
}

TicketCategory Ticket::getCategory() const noexcept {
    return category;
}

TicketStatus Ticket::getStatus() const noexcept {
    return state->getStatus();
}

std::string Ticket::getStatusName() const {
    return state->getName();
}

const std::string& Ticket::getCreatedAt() const noexcept {
    return createdAt;
}

const std::string& Ticket::getResolutionNote() const noexcept {
    return resolutionNote;
}

std::shared_ptr<const Customer> Ticket::getAuthor() const noexcept {
    return author;
}

std::shared_ptr<SupportEngineer> Ticket::getAssignee() const noexcept {
    return assignee;
}

const std::vector<TicketComment>& Ticket::getComments() const noexcept {
    return comments;
}

void Ticket::attachObserver(std::shared_ptr<ITicketObserver> observer) {
    if (!observer) {
        return;
    }
    const auto it = std::find(observers.begin(), observers.end(), observer);
    if (it == observers.end()) {
        observers.push_back(std::move(observer));
    }
}

void Ticket::detachObserver(const std::shared_ptr<ITicketObserver>& observer) {
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void Ticket::notifyCreated() const {
    for (const auto& observer : observers) {
        observer->onTicketCreated(*this);
    }
}

void Ticket::notifyAssigned(const SupportEngineer& engineer) const {
    for (const auto& observer : observers) {
        observer->onTicketAssigned(*this, engineer);
    }
}

void Ticket::notifyStatusChanged(TicketStatus oldStatus, TicketStatus newStatus) const {
    for (const auto& observer : observers) {
        observer->onTicketStatusChanged(*this, oldStatus, newStatus);
    }
}

void Ticket::setStateInternal(std::unique_ptr<ITicketState> nextState) {
    state = std::move(nextState);
}

void Ticket::setAssigneeInternal(std::shared_ptr<SupportEngineer> newAssignee) {
    if (assignee == newAssignee) {
        return;
    }
    if (assignee) {
        assignee->decrementLoad();
    }
    assignee = std::move(newAssignee);
    if (assignee) {
        assignee->incrementLoad();
        notifyAssigned(*assignee);
    }
}

void Ticket::setResolutionNoteInternal(std::string note) {
    resolutionNote = std::move(note);
}

void Ticket::appendCommentInternal(TicketComment comment) {
    comments.push_back(std::move(comment));
}

void Ticket::assignEngineer(std::shared_ptr<SupportEngineer> engineer) {
    state->assign(*this, std::move(engineer));
}

void Ticket::resolve(const std::string& note) {
    state->resolve(*this, note);
}

void Ticket::close() {
    state->close(*this);
}

void Ticket::reopen(const std::string& reason) {
    state->reopen(*this, reason);
}

void Ticket::addComment(const User& commenter, const std::string& text) {
    if (text.empty()) {
        throw std::invalid_argument("Текст комментария не может быть пустым");
    }
    if (getStatus() == TicketStatus::Closed) {
        throw std::logic_error("Нельзя добавлять комментарии к закрытой заявке");
    }
    comments.push_back(TicketComment{
        commenter.getId(),
        commenter.getName(),
        commenter.getRole(),
        text,
        currentTimestamp()
    });
}

} // namespace vkr::domain
