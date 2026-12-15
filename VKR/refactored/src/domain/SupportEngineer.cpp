#include "domain/SupportEngineer.h"
#include <stdexcept>
#include <utility>

namespace vkr::domain {

SupportEngineer::SupportEngineer(int id,
                                 std::string name,
                                 std::string email,
                                 std::string department,
                                 TicketCategory specialization)
    : User(id, std::move(name), std::move(email)),
      department(std::move(department)),
      specialization(specialization) {
    if (this->department.empty()) {
        throw std::invalid_argument("Отдел инженера не может быть пустым");
    }
}

const std::string& SupportEngineer::getDepartment() const noexcept {
    return department;
}

TicketCategory SupportEngineer::getSpecialization() const noexcept {
    return specialization;
}

int SupportEngineer::getActiveTicketsCount() const noexcept {
    return activeTicketsCount;
}

void SupportEngineer::incrementLoad() noexcept {
    ++activeTicketsCount;
}

void SupportEngineer::decrementLoad() noexcept {
    if (activeTicketsCount > 0) {
        --activeTicketsCount;
    }
}

std::string SupportEngineer::getRole() const {
    return "Инженер поддержки";
}

std::string SupportEngineer::getDetails() const {
    return "Отдел: " + department + " | Специализация: " + toString(specialization) +
           " | В работе: " + std::to_string(activeTicketsCount);
}

} // namespace vkr::domain
