
Ðàñøèðåíèå (ðàáîòû ¹1–3) ñ èñïîëüçîâàíèåì ïàòòåðíîâ **«Àäàïòåð»**, **«Ïðîêñè»**, èäèîìû **RAII**.


```mermaid
classDiagram
    class LogEvent {
        +string timestamp
        +string level
        +string source
        +string message
        +getCurrentTimestamp() string
    }

    class ILogFormatter {
        <<interface>>
        +format(event: LogEvent) string
    }

    class TextFormatter {
        +format(event: LogEvent) string
    }

    class JsonFormatter {
        +format(event: LogEvent) string
    }

    class CsvFormatter {
        +format(event: LogEvent) string
    }

    class ILogger {
        <<interface>>
        +log(event: LogEvent) void
        +setFormatter(formatter: shared_ptr~ILogFormatter~) void
    }

    class ConsoleLogger {
        -formatter_: shared_ptr~ILogFormatter~
        +log(event: LogEvent) void
    }

    class FileLogger {
        -file_: ofstream
        -formatter_: shared_ptr~ILogFormatter~
        +log(event: LogEvent) void
    }

    class NullLogger {
        +log(event: LogEvent) void
    }

    class LoggingProxy {
        -currentLogger_: unique_ptr~ILogger~
        -formatter_: shared_ptr~ILogFormatter~
        +log(event: LogEvent) void
        +setLogger(logger: unique_ptr~ILogger~) void
        +setFormatter(formatter: shared_ptr~ILogFormatter~) void
        +setLoggerFromString(type: string, filename: string) void
        +setFormatterFromString(type: string) void
    }

    class GameFacade {
        -logger_: shared_ptr~LoggingProxy~
        +processInput(input: string) string
    }

    class Unit
    class Base
    class NeutralObject
    class TerrainProxy

    ILogFormatter <|.. TextFormatter
    ILogFormatter <|.. JsonFormatter
    ILogFormatter <|.. CsvFormatter

    ILogger <|.. ConsoleLogger
    ILogger <|.. FileLogger
    ILogger <|.. NullLogger
    ILogger <|.. LoggingProxy

    LoggingProxy o--> ILogger : delegates to currentLogger_
    LoggingProxy o--> ILogFormatter : holds formatter_
    ConsoleLogger o--> ILogFormatter
    FileLogger o--> ILogFormatter

    ILogger ..> LogEvent : uses
    ILogFormatter ..> LogEvent : formats

    GameFacade *-- LoggingProxy : owns shared_ptr
    GameFacade --> Unit : injects ILogger
    GameFacade --> Base : injects ILogger
    GameFacade --> NeutralObject : injects ILogger
    GameFacade --> TerrainProxy : injects ILogger
```

1. **`LogEvent`** — ñòðóêòóðà ñîáûòèÿ, õðàíÿùàÿ ìåòêó âðåìåíè â ôîðìàòå ISO-8601 (`getCurrentTimestamp()`), óðîâåíü (`INFO`, `WARNING`, `ERROR`, `ALERT`), èñòî÷íèê (`USER`, `UNIT:<type>`, `BASE`, `COMBAT`, `ENV`) è òåêñò ñîîáùåíèÿ.
2. **`ILogFormatter` (Ïàòòåðí «Àäàïòåð»)** — ïðåîáðàçóåò `LogEvent` â òðåáóåìîå ñòðîêîâîå ïðåäñòàâëåíèå:
   * `TextFormatter` — `[timestamp] [level] [source] message`
   * `JsonFormatter` — JSON-îáúåêò ñ ýêðàíèðîâàíèåì ñïåöñèìâîëîâ (`\"`, `\\`, `\n`, `\t` è äð.)
   * `CsvFormatter` — `timestamp;level;source;message` ñ çàìåíîé `;` è ïåðåâîäîâ ñòðîê íà ïðîáåëû
3. **`ILogger` è ðåàëèçàöèè** — ïðèåìíèêè ëîãîâ:
   * `ConsoleLogger` — âûâîä â `std::cout`
   * `FileLogger` — çàïèñü â ôàéë ÷åðåç `std::ofstream` ïî èäèîìå **RAII** (îòêðûòèå â êîíñòðóêòîðå, çàêðûòèå â äåñòðóêòîðå, çàïðåò êîïèðîâàíèÿ `= delete`)
   * `NullLogger` — çàãëóøêà äëÿ îòêëþ÷åíèÿ ëîãèðîâàíèÿ áåç èçìåíåíèÿ êëèåíòñêîãî êîäà
4. **`LoggingProxy` (Ïàòòåðí «Ïðîêñè»)** — åäèíàÿ òî÷êà äîñòóïà äëÿ èãðîâûõ ïîäñèñòåì (`GameFacade`, `Unit`, `Base`, `NeutralObject`, `TerrainProxy`). Ïîçâîëÿåò â ðàíòàéìå ïåðåêëþ÷àòü ïðèåìíèê (`set_logger`) è ôîðìàò (`set_format`), à ïðè çàìåíå `FileLogger` ñòàðûé ôàéë çàêðûâàåòñÿ àâòîìàòè÷åñêè.

* **Ïåðåäà÷à áåç ëèøíèõ êîïèé**: òÿæåëûå îáúåêòû è ñîáûòèÿ (`const LogEvent&`, `const std::string&`, `const Unit&`) ïåðåäàþòñÿ ïî êîíñòàíòíîé ññûëêå; âëàäåþùèå çàâèñèìîñòè ïåðåäàþòñÿ ÷åðåç `std::unique_ptr` (`std::move`), à ðàçäåëÿåìûé ëîããåð — ÷åðåç `std::shared_ptr`.
* **Èçìåíåíèå âõîäíûõ îáúåêòîâ**:
  * `Unit::attackTarget(Unit& target, int targetTerrainBonus)` — èçìåíÿåò ñîñòîÿíèå îáúåêòà `target` (óìåíüøàåò çäîðîâüå ÷åðåç `target.takeDamage(...)`).
  * `NeutralObject::interact(Unit& unit)` / `operator+=(Unit& unit, NeutralObject& obj)` — èçìåíÿåò õàðàêòåðèñòèêè èëè ðåñóðñû ïåðåäàííîãî þíèòà (`unit`) è ïåðåâîäèò ñàì íåéòðàëüíûé îáúåêò â ñîñòîÿíèå `isConsumed_ = true`.
  * `Base::createUnit(const UnitFactory& factory, GameField& field, ...)` — äîáàâëÿåò ñîçäàííîãî þíèòà â ïåðåäàííîå èãðîâîå ïîëå `field` è ðåãèñòðèðóåò áàçó êàê íàáëþäàòåëÿ.
  * `Unit::parse(std::istream&)`, `Base::parse(std::istream&)`, `NeutralObject::parse(std::istream&)` — èçìåíÿþò ïîçèöèþ ÷òåíèÿ âõîäíîãî ïîòîêà `std::istream&` è âûáðàñûâàþò `std::runtime_error` ïðè íåêîððåêòíûõ äàííûõ.


1. Îòêðîéòå ðåøåíèå/ïðîåêò `game.vcxproj` â Visual Studio 2022.
2. Óáåäèòåñü, ÷òî â ñâîéñòâàõ ïðîåêòà âûáðàí ñòàíäàðò **ISO C++17 (`/std:c++17`)**.
3. Ñîáåðèòå ïðîåêò (`Ctrl+Shift+B`) è çàïóñòèòå (`Ctrl+F5`).

```bash
# GCC / MinGW (C++17)
g++ -std=c++17 -O2 Attributes.cpp Base.cpp Building.cpp Commands.cpp Factories.cpp GameFacade.cpp GameField.cpp GameFieldIterator.cpp GameMediator.cpp Handlers.cpp LogEvent.cpp Formatters.cpp Loggers.cpp LoggingProxy.cpp NeutralObjects.cpp Observer.cpp Terrain.cpp TerrainMap.cpp Unit.cpp Units.cpp game.cpp -o game.exe
./game.exe
```

* `set_logger console` — âûâîä ëîãîâ â êîíñîëü
* `set_logger file <filename>` — çàïèñü ëîãîâ â óêàçàííûé ôàéë (íàïðèìåð, `set_logger file game_log.json`)
* `set_logger null` (èëè `set_logger console null`) — îòêëþ÷åíèå ëîãèðîâàíèÿ
* `set_format <text|json|csv>` — ïåðåêëþ÷åíèå ôîðìàòà âûâîäà íà ëåòó
