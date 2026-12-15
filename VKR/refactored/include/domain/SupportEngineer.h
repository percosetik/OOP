#pragma once

#include "domain/DomainTypes.h"
#include "domain/User.h"
#include <string>

namespace vkr::domain {

/**
 * @brief Инженер технической поддержки — исполнитель заявок.
 */
class SupportEngineer final : public User {
private:
    std::string department;
    TicketCategory specialization;
    int activeTicketsCount = 0;

public:
    SupportEngineer(int id,
                    std::string name,
                    std::string email,
                    std::string department,
                    TicketCategory specialization);

    const std::string& getDepartment() const noexcept;
    TicketCategory getSpecialization() const noexcept;
    int getActiveTicketsCount() const noexcept;

    void incrementLoad() noexcept;
    void decrementLoad() noexcept;

    std::string getRole() const override;
    std::string getDetails() const override;
};

} // namespace vkr::domain
