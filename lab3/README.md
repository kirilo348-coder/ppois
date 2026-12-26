# Лабораторная работа №3: Разработка игр

Программа представляет собой симулятор студии разработки игр. Пользователь
создаёт проект, назначает бюджет и роли команды, выполняет производство,
добавляет контент и сюжет, создаёт сборку и выпускает релиз.

Сборка недоступна до завершения производства. Релиз недоступен до создания
подписанной сборки.

## Режимы интерфейса

- создание проекта и выбор жанра: ролевая игра, платформер или стратегия;
- просмотр состояния всех проектов;
- выполнение этапов производства;
- сводка студии;
- раздел «Контент и сюжет проекта» для `Artist` и `Writer`;
- управление предметными группами:
  производство и менеджмент;
  контент и игровые объекты;
  игровые системы;
  качество, платформы и релизная подготовка.
- производственная группа управляет задачами разработчика, спринтами,
  сценариями, задачами и контрольными точками;
- контентная группа управляет концептами, анимациями, ассетами и сюжетом;
- техническая группа управляет движком, рендерером, физикой, звуком,
  управлением, сохранением, локализацией и сетью;
- группа качества управляет тестовыми требованиями, тестами, QA,
  плейтестами, производительностью, платформами и магазином.
- добавление и удаление ассетов;
- изменение лимита текстур;
- добавление, просмотр и удаление реплик;
- проверка наличия реплик и переход сценария в состояние «сюжет принят».

## Предметные классы

Проект содержит 50 предметных классов:

`GameProject`, `DevelopmentTeam`, `Team`, `Developer`, `Designer`, `Artist`,
`Animator`, `SoundDesigner`, `Writer`, `Producer`, `ScrumMaster`, `Sprint`,
`UserStory`, `Task`, `Bug`, `Milestone`, `Engine`, `Renderer`, `PhysicsSystem`,
`AudioSystem`, `InputSystem`, `SaveSystem`, `Localization`, `NetworkSystem`,
`GameScene`, `Level`, `Character`, `Enemy`, `Weapon`, `Inventory`, `Quest`,
`Dialogue`, `Asset`, `Texture`, `Model`, `Animation`, `ParticleEffect`,
`Build`, `Version`, `Repository`, `SourceControl`, `TestPlan`, `TestCase`,
`QAEngineer`, `Playtest`, `PerformanceTest`, `Platform`, `StorePage`,
`MarketingCampaign`, `Release`.

`Studio` является orchestration-классом и не входит в список предметных
классов. `DevelopmentWorkflow` запускает предметные классы в едином цикле
производства.

## Таблица ассоциаций объектов

В таблице разделены связи хранения объектов и взаимодействия на этапах.
Последовательность вызовов не означает, что классы напрямую хранят ссылки
друг на друга.

### Связи хранения

| Владелец | Связанный объект | Кратность и реализация |
|---|---|---|
| `Studio` | `GameProject` | Один ко многим; проекты хранятся в `vector<shared_ptr<...>>` |
| `Studio` | `Team`, `DevelopmentTeam`, `DevelopmentWorkflow`, `Build`, `Release` | Для каждого проекта — не более одного объекта каждого типа; связь хранится в `unordered_map` по ID проекта |
| `DevelopmentWorkflow` | `GameProject`, `DevelopmentTeam`, `Team` | По одному объекту каждого типа; workflow хранит ссылки |
| `DevelopmentWorkflow` | 47 остальных предметных классов из таблицы ниже | По одному объекту каждого типа; workflow содержит их по значению в `tuple` |
| `Writer` | Строки реплик | Один ко многим; строки хранятся в `vector<string>`, это не связь с объектом `Dialogue` |

`Build` и `Release` встречаются и в `tuple` workflow, и в контейнерах
`Studio`: это отдельные экземпляры, выполняющие разные шаги сценария.

### Участие предметных классов в этапах

Внутри этапа workflow последовательно вызывает операции объектов слева
направо. Эти связи — взаимодействия через вызовы методов, а не прямые
ассоциации между соседними классами.

| Этап | Участвующие классы в порядке вызовов |
|---|---|
| Производство | `Developer` → `Producer` → `ScrumMaster` → `Sprint` → `UserStory` → `Task` → `Bug` → `Milestone` → `Repository` → `SourceControl` |
| Контент | `Designer` → `Artist` → `Animator` → `SoundDesigner` → `Writer` → `Character` → `Enemy` → `Weapon` → `Inventory` → `Quest` → `Dialogue` → `GameScene` → `Level` → `Asset` → `Texture` → `Model` → `Animation` → `ParticleEffect` |
| Игровые системы | `Engine` → `Renderer` → `PhysicsSystem` → `AudioSystem` → `InputSystem` → `SaveSystem` → `Localization` → `NetworkSystem` |
| Качество и подготовка релиза | `Build` → `Version` → `TestPlan` → `TestCase` → `QAEngineer` → `Playtest` → `PerformanceTest` → `Platform` → `StorePage` → `MarketingCampaign` → `Release` |

## Исключения

Базовое исключение: `GameDomainException`.

Производные исключения: `InvalidProjectException`, `InvalidTeamException`,
`InvalidSprintException`, `TaskAssignmentException`, `MissingAssetException`,
`InvalidBuildException`, `BuildFailureException`, `TestFailureException`,
`SaveDataException`, `NetworkSessionException`, `ReleaseException`.

## Сборка и тесты

```powershell
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
.\build\game_lab3.exe
```

## Покрытие

```powershell
cmake -S . -B build_coverage -DENABLE_COVERAGE=ON
cmake --build build_coverage --target coverage
```

Отчёт создаётся в папке `coverage-report/`.
