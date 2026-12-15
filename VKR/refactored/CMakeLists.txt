cmake_minimum_required(VERSION 3.16)
project(VkrSupportDesk LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(vkr_core
    src/domain/DomainTypes.cpp
    src/domain/User.cpp
    src/domain/Customer.cpp
    src/domain/SupportEngineer.cpp
    src/domain/TicketStates.cpp
    src/domain/Ticket.cpp
    src/services/AssignmentStrategies.cpp
    src/services/InMemoryTicketRepository.cpp
    src/services/NotificationObservers.cpp
    src/services/SupportDeskService.cpp
    src/presentation/ConsoleTicketPrinter.cpp
)

target_include_directories(vkr_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if (MSVC)
    target_compile_options(vkr_core PRIVATE /W4 /utf-8)
else()
    target_compile_options(vkr_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(support_desk_demo src/main.cpp)
target_link_libraries(support_desk_demo PRIVATE vkr_core)

enable_testing()
add_executable(support_desk_tests tests/test_support_desk.cpp)
target_link_libraries(support_desk_tests PRIVATE vkr_core)
add_test(NAME SupportDeskUnitTests COMMAND support_desk_tests)
