#include "domain/DomainTypes.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace vkr::domain {

std::string toString(TicketStatus status) {
    switch (status) {
        case TicketStatus::New:        return "Новая";
        case TicketStatus::InProgress: return "В работе";
        case TicketStatus::Resolved:   return "Решена";
        case TicketStatus::Closed:     return "Закрыта";
    }
    return "Неизвестно";
}

std::string toString(TicketPriority priority) {
    switch (priority) {
        case TicketPriority::Low:      return "Низкий";
        case TicketPriority::Medium:   return "Средний";
        case TicketPriority::High:     return "Высокий";
        case TicketPriority::Critical: return "Критический";
    }
    return "Неизвестно";
}

std::string toString(TicketCategory category) {
    switch (category) {
        case TicketCategory::Network:  return "Сеть";
        case TicketCategory::Hardware: return "Оборудование";
        case TicketCategory::Software: return "ПО";
        case TicketCategory::Access:   return "Доступы";
        case TicketCategory::Other:    return "Прочее";
    }
    return "Прочее";
}

std::string currentTimestamp() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t rawTime = std::chrono::system_clock::to_time_t(now);
    std::tm localTm{};
#ifdef _WIN32
    localtime_s(&localTm, &rawTime);
#else
    localtime_r(&rawTime, &localTm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&localTm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

} // namespace vkr::domain
