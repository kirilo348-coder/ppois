#include "Studio.h"

#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

constexpr int maximumRoleCount = 20;

}

int readInteger(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value) {
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );
            return value;
        }
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );
        std::cout << "Введите целое число.\n";
    }
}

std::string stageDescription(const ProjectOverview& project) {
    if (project.isReleased) {
        return "релиз опубликован";
    }
    if (project.hasBuild) {
        return "сборка " + project.buildVersion + ", готов к релизу";
    }
    if (project.hasDevelopment) {
        return "разработка завершена, ожидает сборку";
    }
    if (project.hasTeam) {
        return "команда «" + project.teamName + "», ожидает разработки";
    }
    return "идея, ожидает назначения команды";
}

void showProjects(const Studio& studio) {
    const auto projects = studio.getProjectOverviews();
    if (projects.empty()) {
        std::cout << "Пока нет игровых проектов. Создайте первый.\n";
        return;
    }

    std::cout << "\n=== Проекты студии ===\n";
    for (const auto& project : projects) {
        std::cout << '[' << project.id << "] " << project.name
                  << " (" << project.genreName << ")"
                  << " — " << stageDescription(project);
        if (project.hasTeam) {
            std::cout << " (бюджет: " << project.teamBudget
                      << ", специалистов: " << project.teamSize;
            if (project.hasDevelopment) {
                std::cout << ", этапов плана: " << project.milestoneCount
                          << ", очков объёма: " << project.scopePoints;
            }
            std::cout << ')';
        }
        if (project.hasDevelopment) {
            std::cout << " [ассетов: " << project.assetCount
                      << ", текстуры: " << project.textureBudget << " МБ"
                      << ", реплик: " << project.dialogueCount
                      << ", сюжет: "
                      << (project.narrativeReviewed
                          ? "проверен" : "не проверен")
                      << ']';
        }
        std::cout << '\n';
    }
}

void advanceProject(Studio& studio) {
    showProjects(studio);
    const auto projects = studio.getProjectOverviews();
    if (projects.empty()) {
        return;
    }

    const int projectId = readInteger("Номер проекта: ");
    for (const auto& project : projects) {
        if (project.id != projectId) {
            continue;
        }

        if (project.isReleased) {
            std::cout << "Проект уже выпущен.\n";
            return;
        }
        if (!project.hasTeam) {
            std::cout << "Этап 1 из 4: сформируйте команду для игры.\n";
            std::cout << "Название команды: ";
            std::string teamName;
            std::getline(std::cin, teamName);
            const int budget = readInteger("Бюджет команды: ");
            const int roleCount = readInteger("Сколько ролей включить: ");
            if (roleCount <= 0 || roleCount > maximumRoleCount) {
                std::cout << "Количество ролей должно быть от 1 до 20.\n";
                return;
            }
            std::vector<std::string> roles;
            roles.reserve(static_cast<std::size_t>(roleCount));
            for (int index = 0; index < roleCount; ++index) {
                std::cout << "Название роли " << index + 1 << ": ";
                std::string role;
                std::getline(std::cin, role);
                roles.push_back(std::move(role));
            }
            if (!studio.assignTeam(
                    projectId,
                    projectId,
                    teamName,
                    budget,
                    roles
                )) {
                std::cout << "Не удалось назначить команду.\n";
                return;
            }
            std::cout << "Команда сформирована из " << roleCount
                      << " ролей. Следующий этап — производство игры.\n";
            return;
        }
        if (!project.hasDevelopment) {
            std::cout << "Этап 2 из 4: выполняется производство игры.\n"
                      << "Планируются игровые системы, создаются контент,\n"
                      << "сборочные ресурсы и программа тестирования.\n";
            if (studio.runDevelopmentPipeline(projectId)) {
                const auto updated = studio.getProjectOverviews();
                std::cout << (updated[projectId - 1].hasDevelopment
                    ? "Подготовка проекта завершена.\n"
                    : "Подготовка проекта не завершена.\n")
                          << "Следующий этап — управлять предметными группами,\n"
                          << "затем создать сборку.\n";
            } else {
                std::cout << "Не удалось выполнить производство игры.\n";
            }
            return;
        }
        if (!project.hasBuild) {
            std::cout << "Этап 3 из 4: создайте первую сборку игры.\n";
            std::cout << "Номер версии (например, 0.1.0): ";
            std::string version;
            std::getline(std::cin, version);
            if (!studio.addBuild(projectId, version)) {
                std::cout << "Не удалось создать сборку. Проверьте версию.\n";
                return;
            }
            std::cout << "Сборка создана. Следующий этап — выпуск игры.\n";
            return;
        }

        std::cout << "Этап 4 из 4: выпустить подготовленную сборку?\n";
        std::cout << "1. Выпустить релиз\n0. Отмена\n";
        if (readInteger("Выбор: ") == 1
            && studio.publishRelease(projectId)) {
            std::cout << "Игра выпущена!\n";
        } else {
            std::cout << "Выпуск не выполнен.\n";
        }
        return;
    }
    std::cout << "Проекта с таким номером нет.\n";
}

void manageContent(Studio& studio) {
    showProjects(studio);
    const int projectId = readInteger("Номер проекта: ");
    const auto projects = studio.getProjectOverviews();
    bool found = false;
    for (const auto& project : projects) {
        if (project.id != projectId) {
            continue;
        }
        found = true;
        if (!project.hasDevelopment) {
            std::cout << "Сначала выполните этап производства проекта.\n";
            return;
        }
    }
    if (!found) {
        std::cout << "Проекта с таким номером нет.\n";
        return;
    }

    std::cout << "\n============================================================\n"
              << "  КОНТЕНТ И СЮЖЕТ\n"
              << "============================================================\n"
              << "ГРАФИКА И РЕСУРСЫ\n"
              << "  1. Добавить графический ассет\n"
              << "  4. Показать список ассетов\n"
              << "  6. Изменить лимит текстур\n"
              << "  7. Удалить ассет\n"
              << "\nСЦЕНАРИЙ И ДИАЛОГИ\n"
              << "  2. Добавить реплику сценариста\n"
              << "  3. Проверить реплики и принять сюжет\n"
              << "  5. Показать список реплик\n"
              << "  8. Удалить реплику\n"
              << "\n  0. Вернуться в главное меню\n"
              << "============================================================\n";
    switch (readInteger("Выбор: ")) {
        case 1: {
            std::cout << "Название ассета: ";
            std::string assetName;
            std::getline(std::cin, assetName);
            const int textureBudget =
                readInteger("Бюджет текстур в МБ: ");
            std::cout << (studio.addProjectAsset(
                              projectId,
                              assetName,
                              textureBudget
                          )
                              ? "Ассет добавлен.\n"
                              : "Ассет не принят. Проверьте название и бюджет.\n");
            break;
        }
        case 2: {
            std::cout << "Текст реплики: ";
            std::string dialogueLine;
            std::getline(std::cin, dialogueLine);
            std::cout << (studio.addProjectDialogue(projectId, dialogueLine)
                              ? "Реплика добавлена.\n"
                              : "Реплика не принята.\n");
            break;
        }
        case 3:
            std::cout << (studio.reviewProjectNarrative(projectId)
                              ? "Сюжет проверен и принят.\n"
                              : "Добавьте хотя бы одну реплику.\n");
            break;
        case 4: {
            const auto assets = studio.getProjectAssets(projectId);
            if (assets.empty()) {
                std::cout << "Ассетів нет.\n";
            } else {
                std::cout << "Ассеты:\n";
                for (const auto& asset : assets) {
                    std::cout << "- " << asset << '\n';
                }
            }
            break;
        }
        case 5: {
            const auto dialogues = studio.getProjectDialogues(projectId);
            if (dialogues.empty()) {
                std::cout << "Реплик нет.\n";
            } else {
                std::cout << "Реплики:\n";
                for (const auto& dialogue : dialogues) {
                    std::cout << "- " << dialogue << '\n';
                }
            }
            break;
        }
        case 6: {
            const int budget =
                readInteger("Новый лимит текстур в МБ: ");
            std::cout << (studio.setProjectTextureBudget(projectId, budget)
                              ? "Лимит текстур изменён.\n"
                              : "Некорректный лимит текстур.\n");
            break;
        }
        case 7: {
            std::cout << "Название ассета для удаления: ";
            std::string assetName;
            std::getline(std::cin, assetName);
            std::cout << (studio.removeProjectAsset(projectId, assetName)
                              ? "Ассет удалён.\n"
                              : "Ассет не найден.\n");
            break;
        }
        case 8: {
            std::cout << "Текст реплики для удаления: ";
            std::string dialogueLine;
            std::getline(std::cin, dialogueLine);
            std::cout << (studio.removeProjectDialogue(
                              projectId,
                              dialogueLine
                          )
                              ? "Реплика удалена. Сюжет требуется проверить снова.\n"
                              : "Реплика не найдена.\n");
            break;
        }
        case 0:
            break;
        default:
            std::cout << "Такого пункта нет.\n";
            break;
    }
}

void manageDomainGroups(Studio& studio) {
    showProjects(studio);
    const int projectId = readInteger("Номер проекта: ");
    const auto projects = studio.getProjectOverviews();
    bool found = false;
    for (const auto& project : projects) {
        if (project.id == projectId) {
            found = true;
            if (!project.hasDevelopment) {
                std::cout << "Сначала выполните производство проекта.\n";
                return;
            }
            break;
        }
    }
    if (!found) {
        std::cout << "Проекта с таким номером нет.\n";
        return;
    }

    std::cout << "\n============================================================\n"
              << "  УПРАВЛЕНИЕ ПРЕДМЕТНОЙ МОДЕЛЬЮ\n"
              << "============================================================\n"
              << "  1. Производство и проектный менеджмент\n"
              << "     Задачи разработчика, спринты, задачи и спринтовые дефекты\n"
              << "\n  2. Контент и игровые объекты\n"
              << "     Дизайн, ассеты, анимации, персонажи, враги и оружие\n"
              << "\n  3. Игровые системы и техническая настройка\n"
              << "     Движок, рендер, физика, аудио, управление и сеть\n"
              << "\n  4. Качество, платформы и релизная подготовка\n"
              << "     Тесты, QA, плейтест, FPS, платформы и магазин\n"
              << "\n  0. Вернуться в главное меню\n"
              << "============================================================\n";
    switch (readInteger("Выбор: ")) {
        case 1:
            std::cout << "\n=== Производство и менеджмент ===\n"
                      << "1. Добавить задачу разработчика\n"
                      << "2. Завершить задачи разработчика\n"
                      << "3. Запустить и закрыть спринт\n"
                      << "0. Назад\n";
            switch (readInteger("Выбор операции: ")) {
                case 1: {
                    std::cout << "Название задачи: ";
                    std::string title;
                    std::getline(std::cin, title);
                    std::cout << (studio.addDeveloperTask(projectId, title)
                                      ? "Задача добавлена.\n"
                                      : "Задача не принята.\n");
                    break;
                }
                case 2:
                    std::cout << (studio.completeDeveloperTasks(projectId)
                                      ? "Задачи разработчика завершены.\n"
                                      : "Нет активных задач.\n");
                    break;
                case 3:
                    std::cout << (studio.startAndCloseSprint(projectId)
                                      ? "Спринт запущен и закрыт.\n"
                                      : "Спринт нельзя изменить повторно.\n");
                    break;
                case 0:
                    break;
            }
            break;
        case 2:
            std::cout << "\n=== Контент и игровые объекты ===\n"
                      << "1. Добавить концепт дизайнера\n"
                      << "2. Утвердить макет\n"
                      << "3. Добавить анимацию\n"
                      << "0. Назад\n";
            switch (readInteger("Выбор операции: ")) {
                case 1: {
                    std::cout << "Название концепта: ";
                    std::string name;
                    std::getline(std::cin, name);
                    std::cout << (studio.addDesignConcept(projectId, name)
                                      ? "Концепт добавлен.\n"
                                      : "Концепт не принят.\n");
                    break;
                }
                case 2:
                    std::cout << (studio.approveDesignLayout(projectId)
                                      ? "Макет утверждён.\n"
                                      : "Сначала добавьте концепт.\n");
                    break;
                case 3: {
                    std::cout << "Название анимации: ";
                    std::string name;
                    std::getline(std::cin, name);
                    std::cout << (studio.addAnimation(projectId, name)
                                      ? "Анимация добавлена.\n"
                                      : "Анимация не принята.\n");
                    break;
                }
                case 0:
                    break;
            }
            break;
        case 3:
            std::cout << "\n=== Игровые системы ===\n"
                      << "============================================================\n"
                      << "  ИГРОВЫЕ СИСТЕМЫ\n"
                      << "============================================================\n"
                      << "  1. Движок - сборка и hot reload\n"
                      << "  2. Рендерер - кадр и графический pipeline\n"
                      << "  3. Физика - тест столкновений\n"
                      << "  4. Аудио - трек и уровень микса\n"
                      << "  5. Управление - привязка клавиш\n"
                      << "  6. Сохранение - создание и восстановление слота\n"
                      << "  7. Локализация - язык и строки\n"
                      << "  8. Сеть - сессия и число игроков\n"
                      << "\n  0. Вернуться в предметные группы\n"
                      << "============================================================\n";
            switch (readInteger("Выбор операции: ")) {
                case 1:
                    std::cout << (studio.configureEngine(projectId)
                                      ? "Движок настроен.\n"
                                      : "Движок уже настроен.\n");
                    break;
                case 2:
                    std::cout << (studio.configureRenderer(projectId)
                                      ? "Рендерер настроен.\n"
                                      : "Рендерер требует кадр и один раз настраивается.\n");
                    break;
                case 3: {
                    const int collisions =
                        readInteger("Число проверяемых столкновений: ");
                    std::cout << (studio.configurePhysics(projectId, collisions)
                                      ? "Физика настроена.\n"
                                      : "Некорректное число столкновений.\n");
                    break;
                }
                case 4: {
                    std::cout << "Название трека: ";
                    std::string track;
                    std::getline(std::cin, track);
                    const int mix = readInteger("Уровень микса (1-100): ");
                    std::cout << (studio.configureAudio(projectId, track, mix)
                                      ? "Аудио настроено.\n"
                                      : "Некорректные параметры аудио.\n");
                    break;
                }
                case 5: {
                    std::cout << "Привязка управления: ";
                    std::string binding;
                    std::getline(std::cin, binding);
                    std::cout << (studio.configureInput(projectId, binding)
                                      ? "Управление настроено.\n"
                                      : "Привязка не принята.\n");
                    break;
                }
                case 6: {
                    std::cout << "Название слота: ";
                    std::string slot;
                    std::getline(std::cin, slot);
                    std::cout << (studio.configureSaveSlot(projectId, slot)
                                      ? "Сохранение настроено.\n"
                                      : "Слот не принят.\n");
                    break;
                }
                case 7: {
                    std::cout << "Язык в формате RU=Русский: ";
                    std::string language;
                    std::getline(std::cin, language);
                    std::cout << (studio.configureLocalization(projectId, language)
                                      ? "Локализация настроена.\n"
                                      : "Некорректное описание языка.\n");
                    break;
                }
                case 8: {
                    const int clients =
                        readInteger("Число клиентов: ");
                    std::cout << (studio.configureNetwork(projectId, clients)
                                      ? "Сетевая сессия настроена.\n"
                                      : "Некорректное число клиентов.\n");
                    break;
                }
                case 0:
                    break;
            }
            break;
        case 4:
            std::cout << "\n=== Качество и релиз ===\n"
                      << "============================================================\n"
                      << "  КАЧЕСТВО И РЕЛИЗНАЯ ПОДГОТОВКА\n"
                      << "============================================================\n"
                      << "  1. Тестирование - добавить требование\n"
                      << "  2. Тестирование - запустить сценарий\n"
                      << "  3. QA - проверить сборку\n"
                      << "  4. Плейтест - принять отзыв тестировщика\n"
                      << "  5. Производительность - измерить FPS\n"
                      << "  6. Платформа - проверить совместимость\n"
                      << "  7. Магазин - подготовить страницу и выпуск\n"
                      << "\n  0. Вернуться в предметные группы\n"
                      << "============================================================\n";
            switch (readInteger("Выбор операции: ")) {
                case 1: {
                    std::cout << "Тестовое требование: ";
                    std::string requirement;
                    std::getline(std::cin, requirement);
                    std::cout << (studio.addTestRequirement(projectId, requirement)
                                      ? "Требование добавлено.\n"
                                      : "Требование не принято.\n");
                    break;
                }
                case 2: {
                    std::cout << "Название теста: ";
                    std::string testName;
                    std::getline(std::cin, testName);
                    std::cout << (studio.runTestCase(projectId, testName)
                                      ? "Тест выполнен успешно.\n"
                                      : "Тест не выполнен.\n");
                    break;
                }
                case 3: {
                    std::cout << "Название сборки: ";
                    std::string buildName;
                    std::getline(std::cin, buildName);
                    std::cout << (studio.inspectBuild(projectId, buildName)
                                      ? "Сборка проверена.\n"
                                      : "Название сборки некорректно.\n");
                    break;
                }
                case 4: {
                    std::cout << "Имя тестировщика: ";
                    std::string tester;
                    std::getline(std::cin, tester);
                    std::cout << (studio.runPlaytest(projectId, tester)
                                      ? "Плейтест проведён.\n"
                                      : "Тестировщик не принят.\n");
                    break;
                }
                case 5: {
                    const int fps = readInteger("Измеренный FPS: ");
                    std::cout << (studio.measurePerformance(projectId, fps)
                                      ? "Показатель производительности сохранён.\n"
                                      : "FPS должен быть от 1 до 1000.\n");
                    break;
                }
                case 6: {
                    std::cout << "Название платформы: ";
                    std::string platform;
                    std::getline(std::cin, platform);
                    std::cout << (studio.enablePlatform(projectId, platform)
                                      ? "Платформа подключена.\n"
                                      : "Платформа не принята.\n");
                    break;
                }
                case 7: {
                    std::cout << "Название страницы магазина: ";
                    std::string title;
                    std::getline(std::cin, title);
                    std::cout << (studio.publishStorePage(projectId, title)
                                      ? "Страница магазина подготовлена.\n"
                                      : "Название страницы некорректно.\n");
                    break;
                }
                case 0:
                    break;
            }
            break;
        case 0:
            break;
        default:
            std::cout << "Такого пункта нет.\n";
            break;
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Studio studio;
    bool running = true;

    std::cout << "Симулятор студии разработки игр\n"
              << "Это не сама видеоигра: вы управляете выпуском проектов.\n"
              << "Цикл: команда, производство, сборка и релиз.\n";

    while (running) {
        std::cout << "\n============================================================\n"
                  << "  СТУДИЯ РАЗРАБОТКИ ИГР - ГЛАВНОЕ МЕНЮ\n"
                  << "============================================================\n"
                  << "ПРОЕКТЫ\n"
                  << "  1. Создать проект и выбрать жанр\n"
                  << "  2. Просмотреть проекты, этапы и показатели\n"
                  << "  3. Выполнить следующий этап жизненного цикла\n"
                  << "  4. Показать сводку студии и выпуска релизов\n"
                  << "\nПРЕДМЕТНАЯ МОДЕЛЬ\n"
                  << "  5. Контент и сюжет - ассеты, текстуры, реплики\n"
                  << "  6. Управление предметными группами - 4 раздела\n"
                  << "\n  0. Выход из программы\n"
                  << "============================================================\n";

        switch (readInteger("Выбор: ")) {
            case 1: {
                std::cout << "Название игры: ";
                std::string name;
                std::getline(std::cin, name);
                    std::cout << "Выберите жанр:\n"
                              << "1. Ролевая игра\n"
                              << "2. Платформер\n"
                              << "3. Стратегия\n";
                    GameProject::Genre genre = GameProject::Genre::RolePlaying;
                    switch (readInteger("Жанр: ")) {
                        case 2:
                            genre = GameProject::Genre::Platformer;
                            break;
                        case 3:
                            genre = GameProject::Genre::Strategy;
                            break;
                        default:
                            genre = GameProject::Genre::RolePlaying;
                            break;
                    }
                    if (studio.createProject(name, genre)) {
                    const auto projects = studio.getProjectOverviews();
                    std::cout << "Проект создан под номером "
                              << projects.back().id
                              << ". Теперь назначьте ему команду.\n";
                } else {
                    std::cout << "Название не должно быть пустым.\n";
                }
                break;
            }
            case 2:
                showProjects(studio);
                break;
            case 3:
                advanceProject(studio);
                break;
            case 4:
                std::cout << "\nПроектов: " << studio.projectCount()
                          << "\nВыпущено релизов: "
                          << studio.releasedProjectCount() << '\n';
                showProjects(studio);
                break;
            case 5:
                manageContent(studio);
                break;
            case 6:
                manageDomainGroups(studio);
                break;
            case 0:
                running = false;
                break;
            default:
                std::cout << "Такого пункта меню нет.\n";
                break;
        }
    }
    return 0;
}
