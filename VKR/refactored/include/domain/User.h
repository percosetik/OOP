#pragma once

#include <string>

namespace vkr::domain {

/**
 * @brief Абстрактный базовый класс участника системы поддержки.
 *
 * Содержит только доменные атрибуты и контракт роли (SRP, ISP:
 * логика консольного вывода вынесена в слой представления).
 */
class User {
private:
    int id;
    std::string name;
    std::string email;

public:
    User(int id, std::string name, std::string email);
    virtual ~User() = default;

    User(const User&) = delete;
    User& operator=(const User&) = delete;

    int getId() const noexcept;
    const std::string& getName() const noexcept;
    const std::string& getEmail() const noexcept;

    virtual std::string getRole() const = 0;
    virtual std::string getDetails() const = 0;
};

} // namespace vkr::domain
