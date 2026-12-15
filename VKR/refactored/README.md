# 3. Доработанное решение и диаграмма классов

Доработанная объектно-ориентированная архитектура информационной системы учёта заявок службы технической поддержки (`C++17`), переработанная по итогам ревью одногруппника ([Issue #1 от `@aleksandrinasa`](https://github.com/percosetik/OOP/issues/1)) с применением принципов **SOLID** и паттернов проектирования (**State**, **Observer**, **Strategy**, **Repository**).

---

## 1. Диаграмма классов (UML)

```mermaid
classDiagram
    direction TB

    class TicketStatus {
        <<enumeration>>
        New
        InProgress
        Resolved
        Closed
    }

    class TicketPriority {
        <<enumeration>>
        Low
        Medium
        High
        Critical
    }

    class TicketCategory {
        <<enumeration>>
        Network
        Hardware
        Software
        Access
        Other
    }

    class TicketComment {
        <<struct>>
        +int authorId
        +string authorName
        +string authorRole
        +string text
        +string timestamp
    }

    class User {
        <<abstract>>
        -int id
        -string name
        -string email
        +User(id, name, email)
        +getId() int
        +getName() string
        +getEmail() string
        +getRole()* string
        +getDetails()* string
    }

    class Customer {
        -string organizationUnit
        +Customer(id, name, email, organizationUnit)
        +getOrganizationUnit() string
        +getRole() string
        +getDetails() string
    }

    class SupportEngineer {
        -string department
        -TicketCategory specialization
        -int activeTicketsCount
        +SupportEngineer(id, name, email, department, specialization)
        +getDepartment() string
        +getSpecialization() TicketCategory
        +getActiveTicketsCount() int
        +incrementLoad() void
        +decrementLoad() void
        +getRole() string
        +getDetails() string
    }

    class Ticket {
        -int id
        -string title
        -string description
        -TicketPriority priority
        -TicketCategory category
        -string createdAt
        -string resolutionNote
        -shared_ptr~const Customer~ author
        -shared_ptr~SupportEngineer~ assignee
        -unique_ptr~ITicketState~ state
        -vector~TicketComment~ comments
        -vector~shared_ptr~ITicketObserver~~ observers
        +Ticket(id, title, description, priority, category, author)
        +getStatus() TicketStatus
        +getStatusName() string
        +attachObserver(observer) void
        +detachObserver(observer) void
        +notifyCreated() void
        +assignEngineer(engineer) void
        +resolve(note) void
        +close() void
        +reopen(reason) void
        +addComment(commenter, text) void
    }

    class ITicketState {
        <<interface>>
        +getStatus()* TicketStatus
        +getName()* string
        +assign(ticket, engineer)* void
        +resolve(ticket, resolutionNote)* void
        +close(ticket)* void
        +reopen(ticket, reason)* void
    }

    class TicketStateBase {
        <<abstract>>
        #applyStateTransition(ticket, nextState, oldStatus) void
        #applyAssignee(ticket, engineer) void
        #recordResolution(ticket, resolutionNote) void
        #releaseAssigneeLoad(ticket) void
        #restoreAssigneeLoad(ticket) void
        #appendSystemNote(ticket, note) void
    }

    class NewState {
        +getStatus() TicketStatus
        +getName() string
        +assign(ticket, engineer) void
        +resolve(ticket, resolutionNote) void
        +close(ticket) void
        +reopen(ticket, reason) void
    }

    class InProgressState {
        +getStatus() TicketStatus
        +getName() string
        +assign(ticket, engineer) void
        +resolve(ticket, resolutionNote) void
        +close(ticket) void
        +reopen(ticket, reason) void
    }

    class ResolvedState {
        +getStatus() TicketStatus
        +getName() string
        +assign(ticket, engineer) void
        +resolve(ticket, resolutionNote) void
        +close(ticket) void
        +reopen(ticket, reason) void
    }

    class ClosedState {
        +getStatus() TicketStatus
        +getName() string
        +assign(ticket, engineer) void
        +resolve(ticket, resolutionNote) void
        +close(ticket) void
        +reopen(ticket, reason) void
    }

    class ITicketObserver {
        <<interface>>
        +onTicketCreated(ticket)* void
        +onTicketAssigned(ticket, engineer)* void
        +onTicketStatusChanged(ticket, oldStatus, newStatus)* void
    }

    class EmailNotificationObserver {
        -vector~string~ notifications
        -ostream* outputStream
        +onTicketCreated(ticket) void
        +onTicketAssigned(ticket, engineer) void
        +onTicketStatusChanged(ticket, oldStatus, newStatus) void
        +getNotifications() vector~string~
    }

    class AuditLogObserver {
        -vector~string~ entries
        -ostream* outputStream
        +onTicketCreated(ticket) void
        +onTicketAssigned(ticket, engineer) void
        +onTicketStatusChanged(ticket, oldStatus, newStatus) void
        +getEntries() vector~string~
    }

    class IAssignmentStrategy {
        <<interface>>
        +selectEngineer(ticket, engineers)* shared_ptr~SupportEngineer~
    }

    class SpecializationFirstStrategy {
        +selectEngineer(ticket, engineers) shared_ptr~SupportEngineer~
    }

    class LeastLoadedStrategy {
        +selectEngineer(ticket, engineers) shared_ptr~SupportEngineer~
    }

    class ITicketRepository {
        <<interface>>
        +save(ticket)* void
        +findById(id)* shared_ptr~Ticket~
        +findAll()* vector~shared_ptr~Ticket~~
        +findByStatus(status)* vector~shared_ptr~Ticket~~
    }

    class InMemoryTicketRepository {
        -vector~shared_ptr~Ticket~~ orderedTickets
        -unordered_map~int, shared_ptr~Ticket~~ indexById
        +save(ticket) void
        +findById(id) shared_ptr~Ticket~
        +findAll() vector~shared_ptr~Ticket~
        +findByStatus(status) vector~shared_ptr~Ticket~
    }

    class SupportDeskService {
        -shared_ptr~ITicketRepository~ repository
        -shared_ptr~IAssignmentStrategy~ assignmentStrategy
        -vector~shared_ptr~SupportEngineer~~ engineers
        -vector~shared_ptr~ITicketObserver~~ defaultObservers
        -int nextTicketId
        +SupportDeskService(repository, assignmentStrategy)
        +registerEngineer(engineer) void
        +registerObserver(observer) void
        +setAssignmentStrategy(strategy) void
        +createTicket(...) shared_ptr~Ticket~
        +autoAssignTicket(ticketId) shared_ptr~SupportEngineer~
        +assignTicketManually(ticketId, engineer) void
        +resolveTicket(ticketId, resolutionNote) void
        +closeTicket(ticketId) void
        +reopenTicket(ticketId, reason) void
        +getAllTickets() vector~shared_ptr~Ticket~~
        +getTicketsByStatus(status) vector~shared_ptr~Ticket~~
    }

    class ConsoleTicketPrinter {
        -ostream& out
        +ConsoleTicketPrinter(outputStream)
        +printUser(user) void
        +printUsers(users) void
        +printTicket(ticket) void
        +printTicketList(tickets) void
    }

    User <|-- Customer
    User <|-- SupportEngineer

    ITicketState <|.. TicketStateBase
    TicketStateBase <|-- NewState
    TicketStateBase <|-- InProgressState
    TicketStateBase <|-- ResolvedState
    TicketStateBase <|-- ClosedState

    ITicketObserver <|.. EmailNotificationObserver
    ITicketObserver <|.. AuditLogObserver

    IAssignmentStrategy <|.. SpecializationFirstStrategy
    IAssignmentStrategy <|.. LeastLoadedStrategy

    ITicketRepository <|.. InMemoryTicketRepository

    Ticket "1" *-- "1" ITicketState : state
    Ticket "1" *-- "0..*" TicketComment : comments
    Ticket "0..*" --> "1" Customer : author
    Ticket "0..*" --> "0..1" SupportEngineer : assignee
    Ticket "1" o-- "0..*" ITicketObserver : observers
    Ticket --> TicketStatus
    Ticket --> TicketPriority
    Ticket --> TicketCategory

    SupportDeskService o-- "1" ITicketRepository : repository
    SupportDeskService o-- "1" IAssignmentStrategy : strategy
    SupportDeskService o-- "0..*" SupportEngineer : engineers
    SupportDeskService o-- "0..*" ITicketObserver : defaultObservers
    SupportDeskService ..> Ticket : manages
    InMemoryTicketRepository o-- "0..*" Ticket : stores

    ConsoleTicketPrinter ..> User : displays
    ConsoleTicketPrinter ..> Ticket : displays
```

---

## 2. Какие проблемы предварительной версии устранены

| Проблема предварительной версии | Принятое архитектурное решение | Принцип / Паттерн |
| :--- | :--- | :--- |
| Смешение данных предметной области и `std::cout` в `User` и `Ticket` | Логика печати вынесена в [`ConsoleTicketPrinter`](./include/presentation/ConsoleTicketPrinter.h); из домена удалены `<iostream>` и `<windows.h>` | **SRP**, **ISP** |
| Произвольные строковые статусы (`setStatus("...")`), возможен пропуск этапов или переход назад из `Закрыта` | Жизненный цикл контролируется через [`ITicketState`](./include/domain/ITicketState.h): `NewState` -> `InProgressState` -> `ResolvedState` -> `ClosedState` (с поддержкой `reopen` из `ResolvedState`) | **State**, **OCP** |
| Ограничение `author // может быть только Customer` только в комментарии + сырые указатели | Тип поля `author` изменён на `std::shared_ptr<const Customer>` с проверкой на `nullptr`; метод `addComment(const User&, ...)` полиморфно принимает любого `User` | **LSP**, RAII |
| Прямая зависимость логики от конкретного способа хранения и распределения | Введены абстракции [`ITicketRepository`](./include/services/ITicketRepository.h), [`IAssignmentStrategy`](./include/services/IAssignmentStrategy.h), [`ITicketObserver`](./include/domain/ITicketObserver.h), связанные через [`SupportDeskService`](./include/services/SupportDeskService.h) | **DIP**, **Repository**, **Strategy**, **Observer** |
| Потеря `email`, `description`, приоритета и ошибки регистра `customer.h` / `Customer.h` | Восстановлены `email`, `description`, `TicketPriority`, `TicketCategory`, `TicketComment`, унифицированы имена файлов | Кроссплатформенность и полнота модели |

---

## 3. Структура проекта

- `include/domain/`, `src/domain/` — сущности предметной области (`User`, `Customer`, `SupportEngineer`, `Ticket`, машина состояний `ITicketState`, интерфейс `ITicketObserver`, типы `DomainTypes`).
- `include/services/`, `src/services/` — прикладной слой (`SupportDeskService`), реализации паттернов **Strategy** (`SpecializationFirstStrategy`, `LeastLoadedStrategy`), **Observer** (`EmailNotificationObserver`, `AuditLogObserver`) и **Repository** (`InMemoryTicketRepository`).
- `include/presentation/`, `src/presentation/` — консольное представление (`ConsoleTicketPrinter`).
- `tests/test_support_desk.cpp` — модульные тесты инвариантов, переходов состояний, стратегий, наблюдателей и репозитория.
- [`class_diagram.puml`](./class_diagram.puml) — исходник диаграммы классов в формате PlantUML.

---

## 4. Сборка и запуск

### Через `g++` (C++17)
```bash
# Сборка и запуск демонстрации
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude \
  src/domain/*.cpp src/services/*.cpp src/presentation/*.cpp src/main.cpp \
  -o support_desk_demo
./support_desk_demo

# Сборка и запуск модульных тестов
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude \
  src/domain/*.cpp src/services/*.cpp src/presentation/*.cpp tests/test_support_desk.cpp \
  -o support_desk_tests
./support_desk_tests
```

### Через `CMake`
```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
