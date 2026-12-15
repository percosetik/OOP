#pragma once

#include <iosfwd>
#include <memory>
#include <vector>

namespace vkr::domain {
class User;
class Ticket;
} // namespace vkr::domain

namespace vkr::presentation {

/**
 * @brief Класс консольного представления (выделен из домена согласно SRP).
 */
class ConsoleTicketPrinter final {
private:
    std::ostream& out;

public:
    explicit ConsoleTicketPrinter(std::ostream& outputStream);

    void printUser(const domain::User& user) const;
    void printUsers(const std::vector<std::shared_ptr<domain::User>>& users) const;
    void printTicket(const domain::Ticket& ticket) const;
    void printTicketList(const std::vector<std::shared_ptr<domain::Ticket>>& tickets) const;
};

} // namespace vkr::presentation
