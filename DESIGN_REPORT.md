# PrinterHub — Design Report

Date: 2026-06-03

Version: 1.0

Author: Senior Software Architect

---

## Table of Contents

- [Executive Summary](#executive-summary)
- [Architecture Overview](#architecture-overview)
  - [Clean Architecture Approach](#clean-architecture-approach)
  - [Why keep `PrinterHub.Core` as Pure C++](#why-keep-printerhubcore-as-pure-c)
- [Detailed Project Breakdown](#detailed-project-breakdown)
  - [PrinterHub.Core](#printerhubcore)
    - [Domain](#domain)
    - [Repository / Data Layer](#repository--data-layer)
    - [Logic / Services](#logic--services)
    - [IO Layer](#io-layer)
    - [Patterns Implemented in Core](#patterns-implemented-in-core)
  - [PrinterHub.App (MFC)](#printerhubapp-mfc)
    - [UI Layer & ViewModels](#ui-layer--viewmodels)
    - [Async Handling & EventBus](#async-handling--eventbus)
- [Relationship & Integration](#relationship--integration)
  - [How App references Core](#how-app-references-core)
  - [Observer Pattern & Decoupling (Core → App)](#observer-pattern--decoupling-core-→-app)
- [Design Patterns Mapping (Module D → Files)](#design-patterns-mapping-module-d-→-files)
- [Folder Structure (visual tree)](#folder-structure-visual-tree)
- [Technical Highlights](#technical-highlights)
  - [Memory Safety & RAII](#memory-safety--raii)
  - [Concurrency Model](#concurrency-model)
  - [Modern C++ Features](#modern-c-features)
- [Operational Notes & Trade-offs](#operational-notes--trade-offs)
- [Appendix: Mermaid Diagrams](#appendix-mermaid-diagrams)

---

## Executive Summary

PrinterHub is organized as a two-project solution:

- `PrinterHub.Core` — a pure C++ library (ISO C++17/20), containing domain models, business logic, repositories and file I/O. This is platform-agnostic and can be unit-tested and reused on multiple platforms.

- `PrinterHub.App` — an MFC dialog-based UI that consumes `PrinterHub.Core`. It contains view models, UI controllers, asynchronous UI orchestration and platform glue. It uses an EventBus mechanism to marshal events between background workers and the UI thread.

This split enforces separation of concerns: business rules, domain models and I/O are independent of any UI framework. The App layer is thin and depends on Core only via stable interfaces.

---

## Architecture Overview

### Clean Architecture Approach

The project follows a layered / "Clean Architecture" structure:

- Core Layer (Enterprise/business rules) — independent of UI and platform
  - Domain Entities (Printer, Firmware, Enums)
  - Use-cases / Managers (PrinterManager, Services)
  - Repositories and IO abstractions

- Interface/Adapter Layer — IO components and file format parsers/formatters
  - CSV readers/writers, parsers, formatters

- Framework / UI Layer (PrinterHub.App)
  - MFC dialogs, view models (PrinterVM), UI controllers and presenters
  - Async wrappers that call Core methods and marshal results via EventBus

Benefits:
- Testability: Core can be unit-tested without any MFC/Windows dependency.
- Portability: Core can be reused on non-Windows platforms (CLI, Linux, embedded).
- Maintainability: UI code is small and delegates to Core; changes in UI do not affect business rules.
- Clear responsibility boundaries and fewer accidental dependencies across layers.

### Why keep `PrinterHub.Core` as Pure C++

- Zero MFC / Windows UI dependencies in Core enables:
  - Headless unit tests and CI on non-Windows hosts.
  - Easy reuse in alternate UIs (CLI, Qt, WebAssembly, service).
- Encourages proper layering and dependency direction: UI → Core, not Core → UI.

---

## Detailed Project Breakdown

### PrinterHub.Core

High-level modules inside `PrinterHub.Core`:

- `domain/` — domain models and enums
  - Examples: `Printer.h`, `PrinterStatus.h`, `Priority.h` files contain domain definitions and helper conversions.

- `repository/` / `core/` — generic repository implementations
  - `Repository.h` — templated repository that holds items (supports underlying types like `std::shared_ptr<T>`). Implements in-memory vector + map, filter, find-by-id and load/save semantics.

- `logic/` — business logic, managers and use-cases
  - `PrinterManager` (exposed via `PrinterHubContext`) implements add/filter/cancel/undo logic and raises domain events.

- `io/` — FileReader/FileWriter and CSV abstractions
  - `ICsvParser<T>` / `ICsvFormatter<T>` interfaces
  - `FileReader.h` / `FileWriter.h` provide synchronous CSV read/write implementations
  - `AsyncWorker` is a small utility that executes sync I/O on background thread(s) and invokes callbacks.

- `worker/` — async worker helpers (thin)
  - `AsyncWorker.h` runs functions on detached std::thread or provides templated Load/Save helpers.

- `utils/` — helpers (Utils.h for hashing strings, CStringHasher) and small utility types.

Patterns present in Core:
- Repository (generic templated) — file: `src/core/Repository.h`
- Strategy — parsing/formatting strategies (e.g., `ICsvParser<T>` implementations; search strategies in `SmartSearchParser`)
- State — printer state enums and helpers (e.g., `PrinterStatus`)
- Command — `AddPrinterCommand` (Undo/Redo is referenced)
- Singleton-like service access — `EventBus::Get()` for global event broker
- Adapter — FileReader/FileWriter adapt CSV format to domain objects

(See Design Patterns Mapping section below for exact file mappings.)

### PrinterHub.App (MFC)

Responsibilities:
- Provide dialogs and view components that display printers.
- Presenters/ViewModels transform Core entities for the UI:
  - `PrinterVM` converts `Core::Printer` into UI-friendly strings and formatting.
- Controllers bridge user input to Core actions:
  - `SmartSearchController` handles search input, debouncing and suggestions.
  - `PrinterListPresenter` manages virtual list view rendering and caching.
  - `LoadingIndicator` encapsulates the Segoe Boot animation.
- EventBus-based cross-thread communication:
  - Background worker threads complete I/O/filtering and publish events.
  - App subscribes on the EventBus (via `EventBus::Receiver`) and applies UI updates on the main thread.

Key App files (examples):
- `PrinterHub.AppDlg.h/cpp` — dialog + message maps (now thin and delegating)
- `SmartSearchParser.h/cpp` — search strategy and suggestion generation
- `PrinterVM.h` — view-model used by list presenter
- UI controllers/presenters: `src/ui/controllers/SmartSearchController.*`, `src/ui/presenters/PrinterListPresenter.*`, `src/ui/components/LoadingIndicator.*`

---

## Relationship & Integration

### How App references Core

- The App project links against the Core static library / project reference:
  - In Visual Studio: `PrinterHub.App` has a project reference to `PrinterHub.Core` or links to `PrinterHub.Core.lib`.
- App uses Core's public headers to call managers and domain APIs, specifically via `PrinterHub::Core::PrinterHubContext` which provides access to services like `printer_manager()`.

Integration flow:
1. `PrinterHub.App` constructs or receives a `PrinterHubContext` instance.
2. UI controllers call into `context.printer_manager()->FilterPrinter(...)` or other APIs.
3. Background workers (e.g., `AsyncWorker`) call Core I/O functions (FileReader/FileWriter) and publish results to the EventBus.

### Observer Pattern & Decoupling (Core → App)

- `EventBus` is the central broker (singleton-like accessor `EventBus::Get()`).
- Core publishes domain events (e.g., `OnPrinterAddedEvent`, `OnPrinterFilterAppliedEvent`) to the EventBus after state changes.
- App subscribes with `EventBus::Receiver` instances in presenters/controllers. When events are published, the App receives them and updates UI.
- Crucially: Core does not include any MFC headers or UI code — it only knows about domain events and raises them. App translates those events into UI updates.
- This preserves low coupling (Core unaware of UI) and uses the Observer pattern via an event-bus implementation.

Sequence (high-level):
- User triggers filter → App calls Core manager -> Manager performs filtering -> Manager publishes `OnPrinterFilterAppliedEvent` -> App (subscriber) receives event -> Presenter updates UI.

---

## Design Patterns Mapping (Module D → Implementations)

Below is a mapping from classical design patterns to their implementations in the codebase:

- Repository
  - Pattern: Repository / Generic Container
  - Files: `PrinterHub.Core/src/core/Repository.h`

- Strategy
  - Pattern: Strategy for parsing/formatting and search strategies
  - Files:
    - CSV parsing strategy interface: `ICsvParser.h`
    - Search strategies: `SmartSearchParser.h / .cpp`

- State
  - Pattern: State represented by enums and helper conversion functions
  - Files: `domain/Enum/PrinterStatus.h/.cpp`, `domain/Enum/Priority.h/.cpp`, `domain/Enum/Brand.h/.cpp`

- Command
  - Pattern: Command for undo/redo and discrete actions
  - Files: `Controller/Commands/AddPrinterCommand.*` (and Undo manager referenced in tests)

- Singleton (service locator style)
  - Pattern: Event broker / singleton accessor
  - Files: `core/EventBus.h` (use: `EventBus::Get()`)

- Adapter / Facade (I/O)
  - Pattern: File Reader/Writer act as adapters between CSV and domain objects
  - Files: `io/FileReader.h`, `io/FileWriter.h`, `worker/AsyncWorker.h`

- Observer
  - Pattern: EventBus + Receiver subscribes to events
  - Files: `core/EventBus.h`, event definitions in `Events/DefinedEvent.h`

- Template / Generic Programming
  - Pattern: Repository / FileReader / FileWriter use templates to work with arbitrary `T`
  - Files: `Repository.h`, `FileReader.h`, `FileWriter.h`

---

## Folder Structure (visual tree)

Below is a trimmed visual representation of both projects. This is based on the repository snapshot and shows major folders.

```
PrinterHub.slnx
└── PrinterHub.Core/
    ├── PrinterHub.Core.vcxproj
    ├── src/
    │   ├── core/
    │   │   ├── core_pch.h
    │   │   ├── Repository.h
    │   │   └── ... (other core helpers)
    │   ├── domain/
    │   │   ├── Printer/
    │   │   │   ├── Printer.h
    │   │   │   └── Printer.* 
    │   │   └── Enum/
    │   │       ├── Brand.h/.cpp
    │   │       ├── PrinterStatus.h/.cpp
    │   │       └── Priority.h/.cpp
    │   ├── io/
    │   │   ├── FileReader.h
    │   │   ├── FileWriter.h
    │   │   ├── ICsvParser.h
    │   │   └── ICsvFormatter.h
    │   ├── worker/
    │   │   └── AsyncWorker.h
    │   ├── utils/
    │   │   └── Utils.h
    │   └── ... (tests, pch)
    └── x64/Debug/...

└── PrinterHub.App/
    ├── PrinterHub.App.vcxproj
    ├── src/
    │   ├── PrinterHub.AppDlg.h/.cpp
    │   ├── Logic/
    │   │   ├── SmartSearchParser.h/.cpp
    │   │   ├── Debouncer.h/.cpp
    │   ├── Controller/
    │   │   └── Commands/
    │   │       └── AddPrinterCommand.*
    │   ├── ViewModel/
    │   │   └── PrinterVM.h
    │   ├── ui/
    │   │   ├── controllers/
    │   │   │   └── SmartSearchController.h/.cpp
    │   │   ├── presenters/
    │   │   │   └── PrinterListPresenter.h/.cpp
    │   │   └── components/
    │   │       └── LoadingIndicator.h/.cpp
    │   └── ... (resources, res folder)
    └── x64/Debug/...
```

---

## Technical Highlights

### Memory Safety & RAII
- Smart pointers used pervasively:
  - `std::shared_ptr<T>` for shared ownership of domain objects (parsed CSV objects).
  - `std::unique_ptr<T>` to manage component lifetimes in the UI layer (Dialog owns controllers/presenters).
- RAII idiom is applied for `CFont`/resource owners in `LoadingIndicator`.
- `FileWriter` and `FileReader` use strong-sense ownership for I/O results (`std::vector<std::shared_ptr<T>>`).

### Move semantics & efficient transfers
- `std::move` is used to transfer vectors into events/handlers (`SuggestionEvent{ std::move(suggestions) }`) to avoid copies.
- Asynchronous tasks pass copies or moves of small lightweight data items; larger object graphs use shared_ptr to avoid heavy copies.

### Concurrency Model
- Background work:
  - `AsyncWorker` launches detached `std::thread` tasks to run synchronous I/O (FileReader/FileWriter) and then call the completion callback.
  - Callbacks publish to `EventBus` which subscribers (App presenters/controllers) react to.
- Event marshalling:
  - EventBus is the decoupling/observer mechanism. App subscribers should ensure UI updates are performed on the UI thread (EventBus may provide main-thread dispatch — the App must marshal when necessary).
- Notes:
  - Using detached threads is simple, but for production workloads a thread pool or task-queue is recommended for throughput and resource control.

### Modern C++ features in use
- `if constexpr` for compile-time branches in templated code (smart conversions between underlying types).
- `std::erase_if` used in code paths (requires C++20).
- `std::shared_ptr`, `std::unique_ptr`.
- Template programming and SFINAE-style traits for underlying type extraction.
- Structured bindings and `std::move` for efficiency.
- `std::thread` and lambda captures for asynchronous execution.

---

## Operational Notes & Trade-offs

- EventBus global access is pragmatic for decoupling, but it is effectively a global singleton — consider injecting an `IEventBus` for testability and easier mocking.
- Detached `std::thread` usage is straightforward but can cause runaway thread creation under abuse. Consider migrating `AsyncWorker` to a thread-pool implementation for production.
- Parsing/formatting code currently uses simple CSV splitting. If CSV complexity increases (quoted fields, escaping), consider a robust CSV parser (lightweight, header-only) in Core.
- Date parsing in `SmartSearchParser` was normalized to `YYYY[-MM[-dd]]` which simplifies user experience and keeps the parser deterministic.
- UI components use MFC classes; keep UI logic thin and test the business logic in Core with unit tests.

---

## Appendix: Mermaid Diagrams

### High-level architecture

```mermaid
graph LR
  subgraph Core
    CoreDomain[PrinterHub.Core Domain & Logic]
    CoreIO[FileReader/FileWriter]
    CoreRepo[Repository.h]
    EventBusCore(EventBus)
  end

  subgraph App
    Dialog[PrinterHub.AppDlg (MFC)]
    SmartCtrl[SmartSearchController]
    Presenter[PrinterListPresenter]
    Loading[LoadingIndicator]
    VM[PrinterVM]
  end

  CoreDomain --> CoreRepo
  CoreIO --> CoreDomain
  CoreDomain --> EventBusCore
  EventBusCore --> Presenter
  EventBusCore --> SmartCtrl

  Dialog --> SmartCtrl
  Dialog --> Presenter
  Dialog --> Loading

  SmartCtrl -->|calls| CoreDomain
  Presenter -->|reads| CoreDomain

  style Core fill:#f9f,stroke:#333,stroke-width:1px
  style App  fill:#9ff,stroke:#333,stroke-width:1px
```

### Sequence: User selects suggestion → filter → UI update

```mermaid
sequenceDiagram
  participant UI as Dialog (MFC)
  participant Ctrl as SmartSearchController
  participant Core as PrinterHub.Core (PrinterManager)
  participant Worker as AsyncWorker/IO
  participant EB as EventBus
  participant Presenter as PrinterListPresenter

  UI->>Ctrl: On user selection
  Ctrl->>Loading: StartLoading()
  Ctrl->>Core: printer_manager()->FilterPrinter(predicate)
  Core->>Worker: (internal) perform filtering (may be async)
  Worker->>Core: return filtered results
  Core->>EB: Publish(OnPrinterFilterAppliedEvent)
  EB->>Presenter: Deliver event
  Presenter->>UI: Update virtual list
  UI->>Loading: StopLoading()
```

---

## Closing Notes & Recommendations

- This refactor intentionally preserves the separation between platform-agnostic Core and MFC-specific App.
- Next recommended steps:
  - Add unit tests targeting `PrinterHub.Core` modules (Repository, FileReader, Parser, PrinterManager).
  - Replace detached threads with a thread-pool for `AsyncWorker`.
  - Consider an interface-extraction for EventBus to enable easier mocking for tests.
  - Add integration tests that exercise App<->Core interactions using a headless harness if possible.

If you want, I can:
- Produce a small set of unit-test skeletons (Catch2 or GTest) for `PrinterHub.Core` (Repository, FileReader, Parser).
- Implement a small thread-pool and migrate `AsyncWorker` to use it.
- Extract `IEventBus` interface and adapt components for easier mocking.

---

*End of Design Report*

