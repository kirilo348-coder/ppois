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

`Studio` связывает данные с проектом по его ID. `DevelopmentWorkflow`
получает ссылки на проект и команду, а остальные предметные объекты хранит
по одному в `tuple`. Указание одного этапа рядом с классом означает, что
workflow использует объект на этом этапе; оно не означает прямую связь с
другими классами из той же группы.

| Класс | Связан с | Реализация связи |
|---|---|---|
| `GameProject` | `Studio`, `DevelopmentWorkflow` | Студия хранит проект; workflow хранит ссылку на него |
| `DevelopmentTeam` | `Studio`, `DevelopmentWorkflow` | Студия хранит команду проекта; workflow хранит ссылку на неё |
| `Team` | `Studio`, `DevelopmentWorkflow` | Студия хранит команду проекта; workflow хранит ссылку на неё |
| `Developer` | `DevelopmentWorkflow` | Объект этапа производства хранится по значению |
| `Designer` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Artist` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Animator` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `SoundDesigner` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Writer` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению; хранит реплики |
| `Producer` | `DevelopmentWorkflow` | Объект этапа производства хранится по значению |
| `ScrumMaster` | `DevelopmentWorkflow` | Объект этапа производства хранится по значению |
| `Sprint` | `DevelopmentWorkflow` | Объект этапа производства хранится по значению |
| `UserStory` | `DevelopmentWorkflow` | Объект этапа производства хранится по значению |
| `Task` | `DevelopmentWorkflow` | Объект этапа производства хранится по значению |
| `Bug` | `DevelopmentWorkflow` | Объект этапа производства хранится по значению |
| `Milestone` | `DevelopmentWorkflow` | Объект этапа производства хранится по значению |
| `Repository` | `DevelopmentWorkflow` | Объект этапа производства хранится по значению |
| `SourceControl` | `DevelopmentWorkflow` | Объект этапа производства хранится по значению; workflow вызывает фиксацию и маркировку релиза |
| `Engine` | `DevelopmentWorkflow` | Объект этапа игровых систем хранится по значению |
| `Renderer` | `DevelopmentWorkflow` | Объект этапа игровых систем хранится по значению |
| `PhysicsSystem` | `DevelopmentWorkflow` | Объект этапа игровых систем хранится по значению |
| `AudioSystem` | `DevelopmentWorkflow` | Объект этапа игровых систем хранится по значению |
| `InputSystem` | `DevelopmentWorkflow` | Объект этапа игровых систем хранится по значению |
| `SaveSystem` | `DevelopmentWorkflow` | Объект этапа игровых систем хранится по значению |
| `Localization` | `DevelopmentWorkflow` | Объект этапа игровых систем хранится по значению |
| `NetworkSystem` | `DevelopmentWorkflow` | Объект этапа игровых систем хранится по значению |
| `Character` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Enemy` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Weapon` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Inventory` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Quest` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Dialogue` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `GameScene` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Level` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Asset` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Texture` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Model` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Animation` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `ParticleEffect` | `DevelopmentWorkflow` | Объект этапа контента хранится по значению |
| `Build` | `DevelopmentWorkflow`, `Studio` | В workflow и в студии есть отдельные объекты этого класса |
| `Version` | `DevelopmentWorkflow` | Объект этапа качества и релиза хранится по значению |
| `TestPlan` | `DevelopmentWorkflow` | Объект этапа качества и релиза хранится по значению |
| `TestCase` | `DevelopmentWorkflow` | Объект этапа качества и релиза хранится по значению |
| `QAEngineer` | `DevelopmentWorkflow` | Объект этапа качества и релиза хранится по значению |
| `Playtest` | `DevelopmentWorkflow` | Объект этапа качества и релиза хранится по значению |
| `PerformanceTest` | `DevelopmentWorkflow` | Объект этапа качества и релиза хранится по значению |
| `Platform` | `DevelopmentWorkflow` | Объект этапа качества и релиза хранится по значению |
| `StorePage` | `DevelopmentWorkflow` | Объект этапа качества и релиза хранится по значению |
| `MarketingCampaign` | `DevelopmentWorkflow` | Объект этапа качества и релиза хранится по значению |
| `Release` | `DevelopmentWorkflow`, `Studio` | В workflow и в студии есть отдельные объекты этого класса |

Для каждого проекта студия хранит не более одной команды, одной
`DevelopmentTeam`, одного workflow, одной сборки и одного релиза. Workflow
имеет по одной ссылке на проект и обе команды, а также по одному объекту
каждого предметного класса, перечисленного в его `tuple`. `Build` и `Release`
в таблице отмечены отдельно: объекты внутри workflow и объекты, созданные
студией для проекта, — разные экземпляры. Прямые связи между предметными
классами, если они явно не указаны в коде, не подразумеваются.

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
