#include "domain/User.h"
#include <stdexcept>
#include <utility>

namespace vkr::domain {

User::User(int id, std::string name, std::string email)
    : id(id), name(std::move(name)), email(std::move(email)) {
    if (this->id <= 0) {
        throw std::invalid_argument("Идентификатор пользователя должен быть положительным");
    }
    if (this->name.empty()) {
        throw std::invalid_argument("Имя пользователя не может быть пустым");
    }
    if (this->email.empty() || this->email.find('@') == std::string::npos) {
        throw std::invalid_argument("Некорректный email пользователя");
    }
}

int User::getId() const noexcept {
    return id;
}

const std::string& User::getName() const noexcept {
    return name;
}

const std::string& User::getEmail() const noexcept {
    return email;
}

} // namespace vkr::domain
