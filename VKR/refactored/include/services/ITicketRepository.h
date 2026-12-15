#pragma once

#include "domain/DomainTypes.h"
#include <memory>
#include <unordered_map>
#include <vector>

namespace vkr::domain {
class Ticket;
} // namespace vkr::domain

namespace vkr::services {

/**
 * @brief Абстракция хранилища заявок (паттерн Repository, принцип DIP).
 */
class ITicketRepository {
public:
    virtual ~ITicketRepository() = default;

    virtual void save(std::shared_ptr<domain::Ticket> ticket) = 0;
    virtual std::shared_ptr<domain::Ticket> findById(int id) const = 0;
    virtual std::vector<std::shared_ptr<domain::Ticket>> findAll() const = 0;
    virtual std::vector<std::shared_ptr<domain::Ticket>> findByStatus(
        domain::TicketStatus status) const = 0;
};

/**
 * @brief Хранилище заявок в оперативной памяти для прототипа и модульного тестирования.
 */
class InMemoryTicketRepository final : public ITicketRepository {
private:
    std::vector<std::shared_ptr<domain::Ticket>> orderedTickets;
    std::unordered_map<int, std::shared_ptr<domain::Ticket>> indexById;

public:
    void save(std::shared_ptr<domain::Ticket> ticket) override;
    std::shared_ptr<domain::Ticket> findById(int id) const override;
    std::vector<std::shared_ptr<domain::Ticket>> findAll() const override;
    std::vector<std::shared_ptr<domain::Ticket>> findByStatus(
        domain::TicketStatus status) const override;
};

} // namespace vkr::services
