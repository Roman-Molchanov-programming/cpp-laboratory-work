#include "../headers/CompartmentCarriage.h"
#include "../headers/Exceptions/BaseException.h"
#include "../headers/Exceptions/DuplicateIdException.h"
#include "../headers/Exceptions/FileOperationException.h"
#include "../headers/Exceptions/IndexOutOfRangeException.h"
#include "../headers/Exceptions/InvalidDataException.h"
#include "../headers/Exceptions/InvalidOperationException.h"
#include "../headers/Exceptions/LimitExceededException.h"
#include "../headers/Exceptions/ObjectNotFoundException.h"
#include "../headers/FileManager.h"
#include "../headers/PlatskartCarriage.h"
#include "../headers/SeatingCarriage.h"
#include "../headers/Train.h"
#include <Windows.h>
#include <functional>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

namespace {

void clearInputStream() {
    cin.clear();
    cin.ignore(10000, '\n');
}

optional<size_t> selectTrainIndex(const vector<shared_ptr<Train>> &trains, const string &prompt) {
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return nullopt;
    }
    cout << "\n" << prompt << " (от 1 до " << trains.size() << "): ";
    size_t idx = 0;
    if (!(cin >> idx) || idx < 1 || idx > trains.size()) {
        cout << "Некорректный номер поезда!\n";
        clearInputStream();
        return nullopt;
    }
    return idx - 1;
}

optional<function<bool(const shared_ptr<Carriage> &)>>
promptSubstringPredicate(bool includeNumberCriterion) {
    cout << "\nПо какому критерию искать?\n";
    if (includeNumberCriterion) {
        cout << "1. По номеру вагона\n"
             << "2. По типу вагона (подстрока)\n"
             << "3. По категории комфорта (подстрока)\n";
    } else {
        cout << "1. По типу вагона (подстрока)\n"
             << "2. По категории комфорта (подстрока)\n";
    }
    cout << "Ваш выбор: ";

    int criterion = 0;
    if (!(cin >> criterion)) {
        cout << "Некорректный ввод!\n";
        clearInputStream();
        return nullopt;
    }

    if (includeNumberCriterion && criterion == 1) {
        int num = 0;
        cout << "Введите номер вагона: ";
        if (!(cin >> num)) {
            cout << "Некорректный ввод!\n";
            clearInputStream();
            return nullopt;
        }
        return [num](const shared_ptr<Carriage> &c) { return c && c->getNumber() == num; };
    }

    int textOption = includeNumberCriterion ? criterion - 1 : criterion;
    if (textOption != 1 && textOption != 2) {
        cout << "Неизвестный критерий.\n";
        return nullopt;
    }

    string sub;
    cout << (textOption == 1 ? "Введите подстроку типа: " : "Введите подстроку категории: ");
    cin >> sub;

    if (textOption == 1) {
        return [sub](const shared_ptr<Carriage> &c) {
            return c && c->getType().find(sub) != string::npos;
        };
    }
    return [sub](const shared_ptr<Carriage> &c) {
        return c && c->getComfortCategory().find(sub) != string::npos;
    };
}

void logAndPrintError(const string &prefix, const exception &e) {
    FileManager::logEvent(prefix + ": " + string(e.what()));
    cout << "\n[!] " << prefix << ": " << e.what() << endl;
}

} // namespace

static void printMenu() {
    cout << "\n========== МЕНЮ ==========\n";
    cout << "ЛР 7:\n";
    cout << "1. Сохранить состояние в файл\n";
    cout << "2. Загрузить состояние из файла\n";
    cout << "3. Добавить запись в журнал\n";
    cout << "4. Сформировать отчет\n";
    cout << "5. Создать тестовую систему\n";
    cout << "6. Вывод текущей системы\n";
    cout << "--------------------------\n";
    cout << "7. Показать вагоны поезда\n";
    cout << "8. Изменить данные поезда\n";
    cout << "9. Изменить данные вагона\n";
    cout << "10. Добавить вагон в поезд\n";
    cout << "11. Добавить новый поезд\n";
    cout << "12. Удалить вагон из поезда\n";
    cout << "13. Удалить поезд из системы\n";
    cout << "14. Сравнить поезда по загрузке и вместимости\n";
    cout << "15. Демонстрация работы шаблонного класса Collection<T>\n";
    cout << "16. Найти ПЕРВЫЙ вагон в поезде (findIf)\n";
    cout << "17. Найти ВСЕ вагоны в поезде (filter)\n";
    cout << "0. Выход\n";
    cout << "===========================\n";
    cout << "Выберите пункт меню: ";
}

static string getMenuActionName(int choice) {
    switch (choice) {
    case 1:
        return "Сохранение состояния в файл";
    case 2:
        return "Загрузка состояния из файла";
    case 3:
        return "Добавление записи в журнал";
    case 4:
        return "Формирование текстового отчета";
    case 5:
        return "Создание тестовой системы";
    case 6:
        return "Вывод текущей системы";
    case 7:
        return "Просмотр вагонов поезда";
    case 8:
        return "Изменение данных поезда";
    case 9:
        return "Изменение данных вагона";
    case 10:
        return "Добавление вагона в поезд";
    case 11:
        return "Добавление нового поезда";
    case 12:
        return "Удаление вагона из поезда";
    case 13:
        return "Удаление поезда из системы";
    case 14:
        return "Сравнение поездов";
    case 15:
        return "Демонстрация Collection<T>";
    case 16:
        return "Поиск ПЕРВОГО вагона";
    case 17:
        return "Поиск ВСЕХ вагонов";
    default:
        return "Неизвестное действие";
    }
}

static void handlePrintAll(const vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }
    for (size_t i = 0; i < trains.size(); ++i) {
        cout << "\n--- Поезд №" << (i + 1) << " ---";
        cout << *trains[i];
    }
}

static void handlePrintCarriages(const vector<shared_ptr<Train>> &trains) {
    auto idx = selectTrainIndex(trains, "Выберите номер поезда");
    if (!idx) {
        return;
    }
    const auto &carriages = trains[*idx]->getCarriages();
    cout << "Вагоны выбранного поезда:\n";
    if (carriages.empty()) {
        cout << "  (Вагоны отсутствуют)\n";
    } else {
        for (const auto &c : carriages) {
            cout << *c << endl;
        }
    }
}

static void handleEditTrain(vector<shared_ptr<Train>> &trains) {
    auto idx = selectTrainIndex(trains, "Выберите номер поезда для редактирования");
    if (!idx) {
        return;
    }

    cin.ignore(10000, '\n');
    cout << "Введите новое ФИО машиниста: ";
    string newDriver;
    getline(cin, newDriver);
    trains[*idx]->setDriver(newDriver);

    int newMax = 0;
    cout << "Введите новый лимит вагонов: ";
    while (!(cin >> newMax)) {
        cout << "Ошибка! Введите число: ";
        clearInputStream();
    }
    trains[*idx]->setMaxCarriages(newMax);
    cout << "Данные поезда успешно обновлены!\n";
}

static void handleEditCarriage(vector<shared_ptr<Train>> &trains) {
    auto tIdx = selectTrainIndex(trains, "Выберите номер поезда");
    if (!tIdx) {
        return;
    }

    auto &carriages = trains[*tIdx]->getCarriages();
    if (carriages.empty()) {
        cout << "У выбранного поезда нет вагонов!\n";
        return;
    }

    cout << "Доступные вагоны:\n";
    for (size_t i = 0; i < carriages.size(); ++i) {
        cout << i + 1 << ". " << *carriages[i] << endl;
    }
    cout << "Выберите номер вагона для изменения (от 1 до " << carriages.size() << "): ";
    size_t cIdx = 0;
    if (!(cin >> cIdx) || cIdx < 1 || cIdx > carriages.size()) {
        cout << "Некорректный номер вагона!\n";
        clearInputStream();
        return;
    }

    cin >> *carriages[cIdx - 1];
    cout << "Данные вагона успешно обновлены!\n";
}

static void handleAddCarriage(vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << "\nВ системе нет ни одного поезда! Сначала создайте поезд.\n";
        return;
    }

    cout << "\nДоступные поезда:\n";
    for (size_t i = 0; i < trains.size(); ++i) {
        cout << i + 1 << ". Поезд машиниста " << trains[i]->getDriver() << endl;
    }

    auto trainIndex = selectTrainIndex(trains, "Выберите номер поезда для добавления вагона");
    if (!trainIndex) {
        return;
    }

    cout << "\nВыберите тип вагона:\n"
         << "1. Сидячий\n"
         << "2. Плацкарт\n"
         << "3. Купе\n"
         << "Ваш выбор: ";

    int choice = 0;
    if (!(cin >> choice)) {
        choice = 1;
        clearInputStream();
    }

    shared_ptr<Carriage> newCarriage;
    if (choice == 2) {
        auto c = make_shared<PlatskartCarriage>();
        cin >> *c;
        newCarriage = c;
    } else if (choice == 3) {
        auto c = make_shared<CompartmentCarriage>();
        cin >> *c;
        newCarriage = c;
    } else {
        auto c = make_shared<SeatingCarriage>();
        cin >> *c;
        newCarriage = c;
    }

    *trains[*trainIndex] += newCarriage;
    cout << "Вагон успешно добавлен в поезд!\n";
}

static void handleAddTrain(vector<shared_ptr<Train>> &trains) {
    auto newTrain = make_shared<Train>();
    cin >> *newTrain;
    trains.push_back(newTrain);
    cout << "Поезд добавлен! (Всего поездов: " << trains.size() << ")\n";
}

static void handleDeleteCarriage(vector<shared_ptr<Train>> &trains) {
    auto tIdx = selectTrainIndex(trains, "Выберите номер поезда");
    if (!tIdx) {
        return;
    }

    const auto &train = trains[*tIdx];
    if (train->getCarriages().empty()) {
        cout << "В этом поезде нет вагонов для удаления!\n";
        return;
    }

    cout << "Введите номер вагона для удаления: ";
    int carNum = 0;
    if (!(cin >> carNum)) {
        cout << "Некорректный ввод!\n";
        clearInputStream();
        return;
    }

    int removedCount = *train -= carNum;
    if (removedCount > 0) {
        cout << "Вагон №" << carNum << " успешно удален!\n";
    }
}

static void handleDeleteTrain(vector<shared_ptr<Train>> &trains) {
    auto idx = selectTrainIndex(trains, "Выберите номер поезда для удаления");
    if (!idx) {
        return;
    }

    trains.erase(trains.begin() + static_cast<ptrdiff_t>(*idx));
    cout << "Поезд успешно удален из системы!\n";
}

static void handleCompareTrains(const vector<shared_ptr<Train>> &trains) {
    if (trains.size() < 2) {
        cout << "\nДля сравнения требуется как минимум 2 поезда в системе!\n";
        return;
    }

    cout << "\n--- Сравнение поездов №1 и №2 ---\n";
    if (*trains[0] == *trains[1]) {
        cout << "Поезда полностью идентичны (машинист, лимит и состав вагонов)!\n";
    } else {
        cout << "Поезда различаются.\n";
    }

    if (*trains[0] < *trains[1]) {
        cout << "Поезд №1 содержит МЕНЬШЕ вагонов, чем Поезд №2.\n";
    } else if (*trains[0] > *trains[1]) {
        cout << "Поезд №1 содержит БОЛЬШЕ вагонов, чем Поезд №2.\n";
    } else {
        cout << "Поезда одинаковы по количеству вагонов.\n";
    }

    if (compareTrainCapacity(*trains[0], *trains[1])) {
        cout << "[Дружественная функция] Максимальная вместимость поездов совпадает!\n";
    } else {
        cout << "[Дружественная функция] Максимальная вместимость поездов различается.\n";
    }
}

static void handleDemonstrateTemplates(const vector<shared_ptr<Train>> &trains) {
    cout << "\n=== ДЕМОНСТРАЦИЯ ШАБЛОНА Collection<T> ===\n";

    Collection<shared_ptr<Train>> trainCol;
    for (const auto &t : trains) {
        trainCol.add(t);
    }
    cout << "\n1. Коллекция поездов (Collection<shared_ptr<Train>>):\n";
    trainCol.print();

    Collection<shared_ptr<Carriage>> carriageCol;
    for (const auto &t : trains) {
        for (const auto &c : t->getCarriages()) {
            carriageCol.add(c);
        }
    }

    cout << "\n2. Коллекция всех вагонов в системе (Collection<shared_ptr<Carriage>>):\n";
    if (carriageCol.empty()) {
        cout << "(Нет вагонов)\n";
    } else {
        carriageCol.print();
    }
    cout << endl;
}

static void handleFindFirstCarriage(const vector<shared_ptr<Train>> &trains) {
    auto tIdx = selectTrainIndex(trains, "Выберите номер поезда");
    if (!tIdx) {
        return;
    }

    auto predicate = promptSubstringPredicate(true);
    if (!predicate) {
        return;
    }

    const auto &train = trains[*tIdx];
    const shared_ptr<Carriage> *found = train->findCarriageIf(*predicate);
    auto idx = train->findCarriageIndexIf(*predicate);
    if (idx) {
        cout << "Индекс в коллекции: " << *idx << endl;
    }

    if (found) {
        cout << "\nНайден ПЕРВЫЙ вагон:\n" << **found << endl;
    } else {
        cout << "\nВагон, удовлетворяющий условию, не найден.\n";
    }
}

static void handleFindAllCarriages(const vector<shared_ptr<Train>> &trains) {
    auto tIdx = selectTrainIndex(trains, "Выберите номер поезда");
    if (!tIdx) {
        return;
    }

    auto predicate = promptSubstringPredicate(false);
    if (!predicate) {
        return;
    }

    const auto &train = trains[*tIdx];
    Collection<shared_ptr<Carriage>> result = filter(train->getCarriages(), *predicate);

    if (result.empty()) {
        cout << "\nВагоны, удовлетворяющие условию, не найдены.\n";
    } else {
        cout << "\nНайдено вагонов: " << result.size() << endl;
        for (const auto &c : result) {
            cout << *c << endl;
        }
    }
}

static void handleCreateTestSystem(vector<shared_ptr<Train>> &trains) {
    trains.clear();
    auto c1 = make_shared<CompartmentCarriage>(101, 18, 18);
    auto c2 = make_shared<PlatskartCarriage>(102, 18);
    auto c3 = make_shared<SeatingCarriage>(201, 25);

    auto t1 = make_shared<Train>("Молчанов Р.А.", 3);
    auto t2 = make_shared<Train>("Скиба И.Г.", 2);

    *t1 += c1;
    *t1 += c2;
    *t2 += c3;

    trains.push_back(t1);
    trains.push_back(t2);
    cout << "Тестовая система успешно создана!\n";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    vector<shared_ptr<Train>> trains;
    int choice = -1;

    do {
        printMenu();
        if (!(cin >> choice)) {
            cout << "\nОшибка! Введите целое число.\n";
            clearInputStream();
            choice = -1;
            continue;
        }

        try {
            if (choice != 3 && choice != 0) {
                FileManager::logEvent("Выбран пункт меню: " + getMenuActionName(choice));
            }

            switch (choice) {
            case 1:
                FileManager::saveToFile(trains);
                break;
            case 2:
                FileManager::loadFromFile(trains);
                break;
            case 3: {
                cout << "Введите текст для журнала: ";
                string msg;
                cin.ignore();
                getline(cin, msg);
                FileManager::logEvent(msg);
                cout << "Запись добавлена в журнал.\n";
                break;
            }
            case 4:
                FileManager::generateReport(trains);
                break;
            case 5:
                handleCreateTestSystem(trains);
                break;
            case 6:
                handlePrintAll(trains);
                break;
            case 7:
                handlePrintCarriages(trains);
                break;
            case 8:
                handleEditTrain(trains);
                break;
            case 9:
                handleEditCarriage(trains);
                break;
            case 10:
                handleAddCarriage(trains);
                break;
            case 11:
                handleAddTrain(trains);
                break;
            case 12:
                handleDeleteCarriage(trains);
                break;
            case 13:
                handleDeleteTrain(trains);
                break;
            case 14:
                handleCompareTrains(trains);
                break;
            case 15:
                handleDemonstrateTemplates(trains);
                break;
            case 16:
                handleFindFirstCarriage(trains);
                break;
            case 17:
                handleFindAllCarriages(trains);
                break;
            case 0:
                FileManager::logEvent("Завершение работы программы");
                cout << "\nЗавершение работы программы.\n";
                break;
            default:
                cout << "\nНеверный пункт меню!\n";
                break;
            }
        } catch (const FileOperationException &e) {
            logAndPrintError("Ошибка файла", e);
        } catch (const InvalidDataException &e) {
            logAndPrintError("Ошибка данных", e);
        } catch (const ObjectNotFoundException &e) {
            logAndPrintError("Объект не найден", e);
        } catch (const DuplicateIdException &e) {
            logAndPrintError("Дубликат идентификатора", e);
        } catch (const LimitExceededException &e) {
            logAndPrintError("Нарушение ограничения", e);
        } catch (const InvalidOperationException &e) {
            logAndPrintError("Недопустимая операция", e);
        } catch (const IndexOutOfRangeException &e) {
            logAndPrintError("Выход за пределы", e);
        } catch (const std::exception &e) {
            logAndPrintError("Непредвиденная ошибка", e);
        }
    } while (choice != 0);

    return 0;
}