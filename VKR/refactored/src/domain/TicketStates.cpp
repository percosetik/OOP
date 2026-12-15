#include "domain/ITicketState.h"
#include "domain/SupportEngineer.h"
#include "domain/Ticket.h"
#include <stdexcept>
#include <utility>

namespace vkr::domain {

void TicketStateBase::applyStateTransition(Ticket& ticket,
                                           std::unique_ptr<ITicketState> nextState,
                                           TicketStatus oldStatus) const {
    const TicketStatus newStatus = nextState->getStatus();
    ticket.setStateInternal(std::move(nextState));
    ticket.notifyStatusChanged(oldStatus, newStatus);
}

void TicketStateBase::applyAssignee(Ticket& ticket,
                                    std::shared_ptr<SupportEngineer> engineer) const {
    if (!engineer) {
        throw std::invalid_argument("Нельзя назначить пустого исполнителя (nullptr)");
    }
    ticket.setAssigneeInternal(std::move(engineer));
}

void TicketStateBase::recordResolution(Ticket& ticket,
                                       const std::string& resolutionNote) const {
    if (resolutionNote.empty()) {
        throw std::invalid_argument("При решении заявки необходимо указать описание решения");
    }
    ticket.setResolutionNoteInternal(resolutionNote);
}

void TicketStateBase::releaseAssigneeLoad(Ticket& ticket) const {
    if (auto eng = ticket.getAssignee()) {
        eng->decrementLoad();
    }
}

void TicketStateBase::restoreAssigneeLoad(Ticket& ticket) const {
    if (auto eng = ticket.getAssignee()) {
        eng->incrementLoad();
    }
}

void TicketStateBase::appendSystemNote(Ticket& ticket, const std::string& note) const {
    ticket.appendCommentInternal(TicketComment{
        0,
        "Система",
        "Workflow",
        note,
        currentTimestamp()
    });
}

// --- NewState ---

TicketStatus NewState::getStatus() const noexcept {
    return TicketStatus::New;
}

std::string NewState::getName() const {
    return toString(TicketStatus::New);
}

void NewState::assign(Ticket& ticket, std::shared_ptr<SupportEngineer> engineer) {
    applyAssignee(ticket, engineer);
    appendSystemNote(ticket, "Назначен инженер: " + engineer->getName());
    applyStateTransition(ticket, std::make_unique<InProgressState>(), TicketStatus::New);
}

void NewState::resolve(Ticket&, const std::string&) {
    throw std::logic_error("Нельзя решить заявку в статусе «Новая» без назначения инженера");
}

void NewState::close(Ticket&) {
    throw std::logic_error("Нельзя закрыть заявку в статусе «Новая», минуя решение");
}

void NewState::reopen(Ticket&, const std::string&) {
    throw std::logic_error("Заявка уже находится в статусе «Новая»");
}

// --- InProgressState ---

TicketStatus InProgressState::getStatus() const noexcept {
    return TicketStatus::InProgress;
}

std::string InProgressState::getName() const {
    return toString(TicketStatus::InProgress);
}

void InProgressState::assign(Ticket& ticket, std::shared_ptr<SupportEngineer> engineer) {
    if (!engineer) {
        throw std::invalid_argument("Нельзя назначить пустого исполнителя (nullptr)");
    }
    if (ticket.getAssignee() && ticket.getAssignee()->getId() == engineer->getId()) {
        return;
    }
    applyAssignee(ticket, engineer);
    appendSystemNote(ticket, "Исполнитель переназначен: " + engineer->getName());
}

void InProgressState::resolve(Ticket& ticket, const std::string& resolutionNote) {
    recordResolution(ticket, resolutionNote);
    releaseAssigneeLoad(ticket);
    appendSystemNote(ticket, "Заявка решена: " + resolutionNote);
    applyStateTransition(ticket, std::make_unique<ResolvedState>(), TicketStatus::InProgress);
}

void InProgressState::close(Ticket&) {
    throw std::logic_error("Нельзя закрыть заявку напрямую из статуса «В работе» без резолюции");
}

void InProgressState::reopen(Ticket&, const std::string&) {
    throw std::logic_error("Заявка уже находится в работе");
}

// --- ResolvedState ---

TicketStatus ResolvedState::getStatus() const noexcept {
    return TicketStatus::Resolved;
}

std::string ResolvedState::getName() const {
    return toString(TicketStatus::Resolved);
}

void ResolvedState::assign(Ticket&, std::shared_ptr<SupportEngineer>) {
    throw std::logic_error("Нельзя переназначить решённую заявку; сначала переоткройте её");
}

void ResolvedState::resolve(Ticket&, const std::string&) {
    throw std::logic_error("Заявка уже находится в статусе «Решена»");
}

void ResolvedState::close(Ticket& ticket) {
    appendSystemNote(ticket, "Заявка подтверждена и закрыта");
    applyStateTransition(ticket, std::make_unique<ClosedState>(), TicketStatus::Resolved);
}

void ResolvedState::reopen(Ticket& ticket, const std::string& reason) {
    if (reason.empty()) {
        throw std::invalid_argument("Для переоткрытия заявки необходимо указать причину");
    }
    restoreAssigneeLoad(ticket);
    appendSystemNote(ticket, "Заявка переоткрыта: " + reason);
    applyStateTransition(ticket, std::make_unique<InProgressState>(), TicketStatus::Resolved);
}

// --- ClosedState ---

TicketStatus ClosedState::getStatus() const noexcept {
    return TicketStatus::Closed;
}

std::string ClosedState::getName() const {
    return toString(TicketStatus::Closed);
}

void ClosedState::assign(Ticket&, std::shared_ptr<SupportEngineer>) {
    throw std::logic_error("Нельзя назначить инженера на закрытую заявку");
}

void ClosedState::resolve(Ticket&, const std::string&) {
    throw std::logic_error("Закрытая заявка уже завершена");
}

void ClosedState::close(Ticket&) {
    throw std::logic_error("Заявка уже закрыта");
}

void ClosedState::reopen(Ticket&, const std::string&) {
    throw std::logic_error("Нельзя переоткрыть окончательно закрытую заявку");
}

} // namespace vkr::domain
