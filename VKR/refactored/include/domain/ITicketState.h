#pragma once

#include "domain/DomainTypes.h"
#include <memory>
#include <string>

namespace vkr::domain {

class Ticket;
class SupportEngineer;

/**
 * @brief Интерфейс состояния заявки (паттерн State).
 *
 * Определяет допустимые операции над заявкой на каждом этапе жизненного цикла
 * и предотвращает некорректные переходы между статусами.
 */
class ITicketState {
public:
    virtual ~ITicketState() = default;

    virtual TicketStatus getStatus() const noexcept = 0;
    virtual std::string getName() const = 0;

    virtual void assign(Ticket& ticket, std::shared_ptr<SupportEngineer> engineer) = 0;
    virtual void resolve(Ticket& ticket, const std::string& resolutionNote) = 0;
    virtual void close(Ticket& ticket) = 0;
    virtual void reopen(Ticket& ticket, const std::string& reason) = 0;
};

/**
 * @brief Базовый класс состояний, инкапсулирующий общий механизм переходов.
 */
class TicketStateBase : public ITicketState {
protected:
    void applyStateTransition(Ticket& ticket,
                              std::unique_ptr<ITicketState> nextState,
                              TicketStatus oldStatus) const;
    void applyAssignee(Ticket& ticket, std::shared_ptr<SupportEngineer> engineer) const;
    void recordResolution(Ticket& ticket, const std::string& resolutionNote) const;
    void releaseAssigneeLoad(Ticket& ticket) const;
    void restoreAssigneeLoad(Ticket& ticket) const;
    void appendSystemNote(Ticket& ticket, const std::string& note) const;
};

class NewState final : public TicketStateBase {
public:
    TicketStatus getStatus() const noexcept override;
    std::string getName() const override;

    void assign(Ticket& ticket, std::shared_ptr<SupportEngineer> engineer) override;
    void resolve(Ticket& ticket, const std::string& resolutionNote) override;
    void close(Ticket& ticket) override;
    void reopen(Ticket& ticket, const std::string& reason) override;
};

class InProgressState final : public TicketStateBase {
public:
    TicketStatus getStatus() const noexcept override;
    std::string getName() const override;

    void assign(Ticket& ticket, std::shared_ptr<SupportEngineer> engineer) override;
    void resolve(Ticket& ticket, const std::string& resolutionNote) override;
    void close(Ticket& ticket) override;
    void reopen(Ticket& ticket, const std::string& reason) override;
};

class ResolvedState final : public TicketStateBase {
public:
    TicketStatus getStatus() const noexcept override;
    std::string getName() const override;

    void assign(Ticket& ticket, std::shared_ptr<SupportEngineer> engineer) override;
    void resolve(Ticket& ticket, const std::string& resolutionNote) override;
    void close(Ticket& ticket) override;
    void reopen(Ticket& ticket, const std::string& reason) override;
};

class ClosedState final : public TicketStateBase {
public:
    TicketStatus getStatus() const noexcept override;
    std::string getName() const override;

    void assign(Ticket& ticket, std::shared_ptr<SupportEngineer> engineer) override;
    void resolve(Ticket& ticket, const std::string& resolutionNote) override;
    void close(Ticket& ticket) override;
    void reopen(Ticket& ticket, const std::string& reason) override;
};

} // namespace vkr::domain
