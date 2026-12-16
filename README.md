# MMO RPG — лабораторная работа №4

Лабораторная №4 продолжает английскую версию №3. Остались три фракции, все прежние игровые команды и пакетный ввод через `;`. Команда `help` показывает полный синтаксис. Все координаты на стартовом поле — от 0 до 9.

## Сборка

В Visual Studio 2022 открой папку проекта с `CMakeLists.txt` и запусти цель `MMO-RPG`. Используется C++20. Из терминала:

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\MMO-RPG.exe
```

## Что добавилось

- `LogEvent` хранит время UTC, уровень, источник и сообщение. Источники `USER`, `UNIT`, `BASE`, `COMBAT` и `ENV` отражают ввод, действия юнитов, работу базы, бой и окружение.
- **Адаптер**. `TextFormatter`, `JsonFormatter` и `CsvFormatter` реализуют интерфейс `ILogFormatter`. JSON хранит одно событие на строку. В CSV разделитель — точка с запятой.
- **Прокси**. `LoggingProxy` принимает события через интерфейс `ILogger`. Он перенаправляет их в `ConsoleLogger`, `FileLogger` или `NullLogger`. Формат и получателя можно менять независимо прямо в игре. В начале игры журнал отключён.
- **RAII**. `FileLogger` открывает файл через `std::ofstream` и добавляет записи в конец. При смене получателя старый объект уничтожается, и поток закрывается. Ошибки открытия и записи сообщаются в консоли.
- Операторы `<<` для `Unit`, `Base` и `NeutralObject` используются при создании игровых сообщений для журнала. `TerrainProxy` проверяет проходимость, а боевые события поступают через существующий Observer.

## Четыре сценария

Вводи блоки по порядку в одной чистой сессии.

1. Текст на консоли. Появятся записи `USER`, `BASE`, `ENV`, `UNIT` и `COMBAT`.

   ```text
   set_logger console; set_format text
   create unit melee family kingdom at 5,5; collect unit 0
   create unit range family desert at 5,6; attack unit 0 target 1
   ```

2. JSON в файле. Строки `USER` и `BASE` о строительстве появятся в `game_log.jsonl`, а ответ команды останется в консоли. Файл создаётся в рабочей папке программы.

   ```text
   set_format json; set_logger file game_log.jsonl
   build barracks at 3,3
   ```

3. Отключение и включение. Башня появится в статистике, а её строительство после отключения журнала не попадёт в лог.

   ```text
   set_logger null; build tower at 4,4
   set_logger console; set_format text; stats buildings
   ```

4. Переключение CSV на текст в той же сессии. Для первого перемещения лог будет разделён точками с запятой, для второго — оформлен в квадратных скобках.

   ```text
   set_format csv; move unit 0 to 4,5
   set_format text; move unit 0 to 4,6
   ```

Ландшафт можно изменить командой `terrain swamp at 8,8`. При включённом журнале она создаст запись `ENV`.

