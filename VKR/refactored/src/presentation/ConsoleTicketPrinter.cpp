#include "presentation/ConsoleTicketPrinter.h"
#include "domain/Customer.h"
#include "domain/DomainTypes.h"
#include "domain/SupportEngineer.h"
#include "domain/Ticket.h"
#include "domain/User.h"
#include <ostream>

namespace vkr::presentation {

ConsoleTicketPrinter::ConsoleTicketPrinter(std::ostream& outputStream)
    : out(outputStream) {}

void ConsoleTicketPrinter::printUser(const domain::User& user) const {
    out << "[" << user.getRole() << "] ID: " << user.getId()
        << " | Имя: " << user.getName()
        << " | Email: " << user.getEmail()
        << " | " << user.getDetails() << "\n";
}

void ConsoleTicketPrinter::printUsers(
    const std::vector<std::shared_ptr<domain::User>>& users) const {
    for (const auto& user : users) {
        if (user) {
            printUser(*user);
        }
    }
}

void ConsoleTicketPrinter::printTicket(const domain::Ticket& ticket) const {
    out << "[Заявка #" << ticket.getId() << "] " << ticket.getTitle() << "\n"
        << "  Описание:    " << ticket.getDescription() << "\n"
        << "  Категория:   " << domain::toString(ticket.getCategory())
        << " | Приоритет: " << domain::toString(ticket.getPriority()) << "\n"
        << "  Статус:      " << ticket.getStatusName()
        << " | Создана: " << ticket.getCreatedAt() << "\n"
        << "  Автор:       " << ticket.getAuthor()->getName()
        << " (" << ticket.getAuthor()->getOrganizationUnit() << ")\n";

    if (const auto assignee = ticket.getAssignee()) {
        out << "  Исполнитель: " << assignee->getName()
            << " (" << assignee->getDepartment() << ")\n";
    } else {
        out << "  Исполнитель: Не назначен\n";
    }

    if (!ticket.getResolutionNote().empty()) {
        out << "  Резолюция:   " << ticket.getResolutionNote() << "\n";
    }

    const auto& comments = ticket.getComments();
    if (!comments.empty()) {
        out << "  История / комментарии (" << comments.size() << "):\n";
        for (const auto& c : comments) {
            out << "    - [" << c.authorRole << "] " << c.authorName << ": " << c.text << "\n";
        }
    }
}

void ConsoleTicketPrinter::printTicketList(
    const std::vector<std::shared_ptr<domain::Ticket>>& tickets) const {
    if (tickets.empty()) {
        out << "(Заявки отсутствуют)\n";
        return;
    }
    for (const auto& ticket : tickets) {
        if (ticket) {
            printTicket(*ticket);
            out << "----------------------------------------\n";
        }
    }
}

} // namespace vkr::presentation
