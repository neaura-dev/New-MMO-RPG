# MMO-RPG — лабораторная работа №3

Интерактивное развитие предыдущих лабораторных работ. Проект написан на C++20 (это соответствует требованию C++17 или новее).

## Что сохранено из работ №1–2

- `GameField` — хранит игровые экземпляры юнитов, проверяет границы, лимит и занятость клеток; поддерживает поиск по ID и координатам, итератор, копирование и перемещение.
- `Unit`, `Health` (`unl::health`), `Armor` (`unl::armor`), `Attack` (`unl::attack`) — прежняя модель юнита и характеристики.
- Шесть конкретных юнитов и три прежние фабрики: `KingdomFactory`, `JungleFactory`, `DesertFactory`.
- `Base` — база, ресурсы, лимит юнитов и Observer.
- `TerrainMap`, `TerrainProxy`, ландшафты и нейтральные объекты.
- `IInteractionStrategy` и стратегии алтаря.

Новая игровая сессия использует один `GameField` как источник истины о юнитах. `Base::attach_field()` связывает базу с этим полем; база не создаёт вторую копию активных юнитов. Число юнитов базы берётся из поля.

## Новые паттерны

### Facade — `GameFacade`

Единая точка входа для операций пользователя. Получает запросы от обработчиков и передаёт их посреднику. В фасаде нет отдельного расчёта урона, стоимости строительства или влияния ландшафта.

### Mediator — `GameMediator`

Координирует `GameField`, `Base`, фабрики, `TerrainMap` и нейтральные объекты. Например, при атаке посредник находит обе цели, вызывает прежнюю логику `Unit::trigger`, а после гибели удаляет юнита из поля. База узнаёт о повреждении и гибели через Observer.

### Command — `Command` / `FunctionCommand`

Каждая распознанная команда превращается в объект `FunctionCommand`, который хранит действие с уже разобранными параметрами. Он выполняется через `GameFacade::runCommand`. Парсер только разбирает ввод и не содержит игровой логики.

### Chain of Responsibility — `Handler`

Цепочка состоит из обработчиков групп:
- `UnitHandler` — создание, перемещение, атака, сбор, лечение;
- `BaseHandler` — строительство, исследование, распределение ресурсов, производство;
- `StatsHandler` — просмотр статистики;
- `HelpHandler` — справка.

Если команда известна, но аргументы неверны, пользователь получает подсказку по формату. Если команда неизвестна, цепочка возвращает отдельное сообщение.

## Контракт и правила игры

- Размер поля: 10×10, лимит юнитов: 20.
- Начальная база создаётся при запуске.
- Начальные ресурсы: 200 wood, 150 stone, 100 iron.
- Стоимость здания: 30 wood и 20 stone.
- Исследование: 40 iron. Одно и то же исследование нельзя применить повторно.
- Производство юнита: 20 wood и 10 iron; для производства нужна казарма (`barracks`).
- Сбор с нейтрального объекта: 10 wood за одну клетку. Повторный сбор в той же клетке отклоняется.
- Типы юнитов: `melee`, `range`, `mage`.
- Фракции фабрик: `kingdom`, `jungle`, `desert`.
- Формула урона: `max(0, attack - armor)`. Броня учитывается один раз внутри `Unit::trigger`.
- Лечение восстанавливает здоровье до `max_value`.
- Исследование `attack_upgrade` повышает атаку существующих юнитов на 5; `armor_upgrade` повышает броню на 5. Повторное исследование отклоняется, поэтому бонус не накапливается от просмотра статистики.
- Нейтральный множитель ландшафта равен 1. Проверка проходимости выполняется через `TerrainProxy`.
- Лес размещён в клетке 8,8 (юниты melee не проходят), болото — в 7,7. Алтарь размещён в клетке 5,5; сундук — в клетке 6,5. Алтарь применяет прежнюю стратегию в зависимости от категории юнита.

## Команды

```text
create unit <melee|range|mage> family <kingdom|jungle|desert> at <x>,<y>
move unit <id> to <x>,<y>
attack unit <id> target <id>
collect unit <id>
heal unit <id> target <id>
build <barracks|forge|tower> at <x>,<y>
research <attack_upgrade|armor_upgrade>
distribute <wood|stone|iron> to <building-type> <amount>
produce unit <melee|range|mage> family <kingdom|jungle|desert> at <x>,<y>
stats
stats units
stats teams
stats buildings
stats resources
stats research
demo legacy
help
exit
```

Примеры ID появляются в ответе на создание юнита. Координаты отсчитываются от нуля. Команда `demo legacy` после создания хотя бы одного юнита показывает независимость копии поля и проверку лимита из предыдущих работ.

Команды можно вводить по одной или через `;` в одной строке. Они выполняются по порядку. Команда `stats teams` показывает ID юнитов в каждой фракции.

```text
create unit melee family kingdom at 5,5; create unit range family desert at 5,6; stats teams
```

## Сценарий проверки

Вводить команды по очереди в запущенной программе:

```text
create unit melee family kingdom at 5,5
demo legacy
collect unit 0
create unit range family desert at 5,6
move unit 0 to 4,5
attack unit 0 target 1
build barracks at 3,3
research attack_upgrade
produce unit mage family jungle at 2,3
distribute wood to barracks 50
stats
```

Для проверки отказов:
```text
move unit 0 to 99,99
move unit 0 to 8,8
build barracks at 3,3
research attack_upgrade
produce unit mage family jungle at 2,3
some_unknown_command
create unit
```

Повторное строительство в занятой клетке, повторное исследование и повторный сбор с уже использованного нейтрального объекта должны быть отклонены без списания ресурсов или изменения координат.

## Сборка

### CMake

Из корневой папки проекта:

```bash
cmake -S . -B build
cmake --build build
```

Запуск:
- Windows: `build/Debug/MMO-RPG.exe` (Visual Studio) или путь к исполняемому файлу, созданному выбранным генератором.
- Linux/macOS: `./build/MMO-RPG`.

### Visual Studio

Откройте CMake-проект по `CMakeLists.txt`, дождитесь конфигурации и запустите цель `MMO-RPG`.

## Владение объектами

`GameField` владеет юнитами через `std::unique_ptr<Unit>`. `GameMediator` хранит ссылки на поле и карту, а также `std::shared_ptr<Base>`. Подписка юнита на базу хранится как `weak_ptr` в `IObservable`, поэтому не создаёт цикл владения. При копировании юнита список подписчиков не копируется. Фабрики возвращают `unique_ptr`, а `GameField` принимает владение.

## Диаграмма архитектуры

```mermaid
classDiagram
    class GameFacade {
      +createUnit()
      +moveUnit()
      +attack()
      +buildBuilding()
      +research()
      +processInput()
    }
    class GameMediator {
      +create_unit()
      +move_unit()
      +attack()
      +build_building()
      +produce_unit()
      +stats()
    }
    class Command {
      <<interface>>
      +execute()
    }
    class FunctionCommand {
      +execute()
    }
    class Handler {
      <<abstract>>
      +handle()
    }
    class UnitHandler
    class BaseHandler
    class StatsHandler
    class HelpHandler
    class GameField
    class Base
    class Unit
    class TerrainMap
    class TerrainProxy
    GameFacade --> GameMediator
    GameFacade --> Handler
    Handler <|-- UnitHandler
    Handler <|-- BaseHandler
    Handler <|-- StatsHandler
    Handler <|-- HelpHandler
    GameFacade ..> Command
    Command <|.. FunctionCommand
    GameMediator --> GameField
    GameMediator --> Base
    GameMediator --> TerrainMap
    GameField o-- Unit
    TerrainMap --> TerrainProxy
    Base ..> Unit : observes events
```

## Таблица адаптаций «было → адаптировано → зачем → сохранённый сценарий»

| Было | Что адаптировано | Зачем | Какой прежний сценарий сохранён |
|---|---|---|---|
| `GameField` и дублирующее хранилище юнитов в `Base` | В новой сессии база подключается к полю через `attach_field`; активные юниты хранятся только в `GameField` | Исключить два независимых набора юнитов и два счётчика | Создание, поиск, перемещение и удаление юнитов через поле |
| `UnitFactory` и три фабрики | Посредник выбирает прежнюю фабрику по имени фракции | Производство и создание используют прежние реализации | Создание всех прежних категорий юнитов |
| `Unit::trigger` и `Armor::reduce_damage` | Атака вызывает `trigger`; броня учитывается только внутри него | Не допускать повторного вычитания брони | Урон и событие повреждения |
| `TerrainMap` и `TerrainProxy` | Посредник проверяет клетку назначения через Proxy до смены позиции | Не менять позицию при отказе | Перемещение с учётом ландшафта |
| `Base` как Observer | Каждый созданный юнит подписывается на базу; база получает события повреждения и гибели | Сохранить наблюдение за юнитами без копирования объектов | Реакция базы на события юнитов |
| `NeutralObject` и Strategy | Сбор вызывает взаимодействие с объектом; алтарь выбирает стратегию по типу юнита | Сохранить прежнее поведение нейтральных объектов | Получение бонуса от алтаря и сбор ресурса |
| Демонстрационные вызовы из `main` | Добавлены Facade, Mediator, Command и цепочка обработчиков | Сделать операции доступными через консоль | Предыдущие фабрики, поле, ландшафт, Observer и Strategy продолжают участвовать в сценариях |

## Проверенные ограничения

- Перед созданием проверяются тип, границы, занятость и лимит.
- Перед перемещением проверяются ID, границы, занятость и проходимость. Позиция меняется только после успешных проверок.
- Перед строительством проверяются тип, границы, занятость и ресурсы; списание выполняется после проверок.
- Перед производством проверяются наличие казармы, свободная клетка, лимит и ресурсы.
- При гибели юнит удаляется из `GameField`; количество базы автоматически уменьшается, так как считается по тому же полю.
- Повторный сбор с одной клетки и повторное исследование отклоняются.
- Неверная известная команда получает сообщение о формате; неизвестная команда получает отдельное сообщение.
