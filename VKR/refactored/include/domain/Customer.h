#pragma once

#include "domain/User.h"
#include <string>

namespace vkr::domain {

/**
 * @brief Заявитель (автор обращений в службу технической поддержки).
 */
class Customer final : public User {
private:
    std::string organizationUnit;

public:
    Customer(int id, std::string name, std::string email, std::string organizationUnit);

    const std::string& getOrganizationUnit() const noexcept;
    std::string getRole() const override;
    std::string getDetails() const override;
};

} // namespace vkr::domain
