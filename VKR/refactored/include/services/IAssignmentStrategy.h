#pragma once

#include <memory>
#include <vector>

namespace vkr::domain {
class Ticket;
class SupportEngineer;
} // namespace vkr::domain

namespace vkr::services {

/**
 * @brief Стратегия подбора инженера поддержки для заявки (паттерн Strategy).
 */
class IAssignmentStrategy {
public:
    virtual ~IAssignmentStrategy() = default;

    virtual std::shared_ptr<domain::SupportEngineer> selectEngineer(
        const domain::Ticket& ticket,
        const std::vector<std::shared_ptr<domain::SupportEngineer>>& engineers) const = 0;
};

/**
 * @brief Приоритет отдаётся инженерам со специализацией, совпадающей с категорией заявки,
 *        при равенстве выбирается инженер с минимальной текущей нагрузкой.
 */
class SpecializationFirstStrategy final : public IAssignmentStrategy {
public:
    std::shared_ptr<domain::SupportEngineer> selectEngineer(
        const domain::Ticket& ticket,
        const std::vector<std::shared_ptr<domain::SupportEngineer>>& engineers) const override;
};

/**
 * @brief Балансировка нагрузки: выбирается наименее загруженный инженер независимо от отдела.
 */
class LeastLoadedStrategy final : public IAssignmentStrategy {
public:
    std::shared_ptr<domain::SupportEngineer> selectEngineer(
        const domain::Ticket& ticket,
        const std::vector<std::shared_ptr<domain::SupportEngineer>>& engineers) const override;
};

} // namespace vkr::services
