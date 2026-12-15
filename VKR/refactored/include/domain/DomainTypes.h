#pragma once

#include <string>

namespace vkr::domain {

enum class TicketStatus {
    New,
    InProgress,
    Resolved,
    Closed
};

enum class TicketPriority {
    Low,
    Medium,
    High,
    Critical
};

enum class TicketCategory {
    Network,
    Hardware,
    Software,
    Access,
    Other
};

struct TicketComment {
    int authorId;
    std::string authorName;
    std::string authorRole;
    std::string text;
    std::string timestamp;
};

std::string toString(TicketStatus status);
std::string toString(TicketPriority priority);
std::string toString(TicketCategory category);
std::string currentTimestamp();

} // namespace vkr::domain
