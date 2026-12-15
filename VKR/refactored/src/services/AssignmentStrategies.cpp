#include "services/IAssignmentStrategy.h"
#include "domain/SupportEngineer.h"
#include "domain/Ticket.h"
#include <limits>

namespace vkr::services {

namespace {

std::shared_ptr<domain::SupportEngineer> findLeastLoaded(
    const std::vector<std::shared_ptr<domain::SupportEngineer>>& engineers,
    const domain::TicketCategory* requiredCategory) {
    std::shared_ptr<domain::SupportEngineer> best;
    int minLoad = std::numeric_limits<int>::max();

    for (const auto& eng : engineers) {
        if (!eng) {
            continue;
        }
        if (requiredCategory && eng->getSpecialization() != *requiredCategory) {
            continue;
        }
        if (eng->getActiveTicketsCount() < minLoad) {
            minLoad = eng->getActiveTicketsCount();
            best = eng;
        }
    }
    return best;
}

} // namespace

std::shared_ptr<domain::SupportEngineer> SpecializationFirstStrategy::selectEngineer(
    const domain::Ticket& ticket,
    const std::vector<std::shared_ptr<domain::SupportEngineer>>& engineers) const {
    const domain::TicketCategory category = ticket.getCategory();
    if (auto specialist = findLeastLoaded(engineers, &category)) {
        return specialist;
    }
    return findLeastLoaded(engineers, nullptr);
}

std::shared_ptr<domain::SupportEngineer> LeastLoadedStrategy::selectEngineer(
    const domain::Ticket&,
    const std::vector<std::shared_ptr<domain::SupportEngineer>>& engineers) const {
    return findLeastLoaded(engineers, nullptr);
}

} // namespace vkr::services
