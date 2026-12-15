#include "domain/Customer.h"
#include <stdexcept>
#include <utility>

namespace vkr::domain {

Customer::Customer(int id, std::string name, std::string email, std::string organizationUnit)
    : User(id, std::move(name), std::move(email)),
      organizationUnit(std::move(organizationUnit)) {
    if (this->organizationUnit.empty()) {
        throw std::invalid_argument("Подразделение заявителя не может быть пустым");
    }
}

const std::string& Customer::getOrganizationUnit() const noexcept {
    return organizationUnit;
}

std::string Customer::getRole() const {
    return "Заявитель";
}

std::string Customer::getDetails() const {
    return "Подразделение: " + organizationUnit;
}

} // namespace vkr::domain
