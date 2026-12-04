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
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <numeric>
#include <set>
#include <string>
#include <vector>

using namespace std;

static void printMenu() {
    cout << "\n========== МЕНЮ ==========\n";
    cout << "ЛР 7:\n";
    cout << "1. Сохранить состояние в файл\n";
    cout << "2. Загрузить состояние из файла\n";
    cout << "3. Добавить запись в журнал\n";
    cout << "4. Сформировать отчет\n";
    cout << "5. Создать тестовую систему\n";
    cout << "6. Вывод текущей системы\n";
    cout << "ЛР 8:\n";
    cout << "7. Группировка поездов по типам вагонов\n";
    cout << "8. Топ-N поездов по вместимости\n";
    cout << "9. Подсчет количества поездов с заданным типом вагона\n";
    cout << "10. Мин/Макс мест в поезде\n";
    cout << "11. Поиск уникальных типов вагонов\n";
    cout << "12. Посчитать среднюю вместимость поездов\n";
    cout << "--------------------------\n";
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
        return "Группировка поездов по типам вагонов";
    case 8:
        return "Топ-N поездов по вместимости";
    case 9:
        return "Подсчет количества поездов с заданным типом вагона";
    case 10:
        return "Мин/Макс мест в поезде";
    case 11:
        return "Поиск уникальных типов вагонов";
    case 12:
        return "Средняя вместимость поездов";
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
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }
    cout << "\nВыберите номер поезда (от 1 до " << trains.size() << "): ";
    size_t idx = 0;
    if (!(cin >> idx) || idx < 1 || idx > trains.size()) {
        cout << "Некорректный номер поезда!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    const auto &carriages = trains[idx - 1]->getCarriages();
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
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }
    cout << "\nВыберите номер поезда для редактирования (от 1 до " << trains.size() << "): ";
    size_t idx = 0;
    if (!(cin >> idx) || idx < 1 || idx > trains.size()) {
        cout << "Некорректный номер поезда!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cin.ignore(10000, '\n');
    cout << "Введите новое ФИО машиниста: ";
    string newDriver;
    getline(cin, newDriver);
    trains[idx - 1]->setDriver(newDriver);

    int newMax = 0;
    cout << "Введите новый лимит вагонов: ";
    while (!(cin >> newMax)) {
        cout << "Ошибка! Введите число: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    trains[idx - 1]->setMaxCarriages(newMax);
    cout << "Данные поезда успешно обновлены!\n";
}

static void handleEditCarriage(vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }
    cout << "\nВыберите номер поезда (от 1 до " << trains.size() << "): ";
    size_t tIdx = 0;
    if (!(cin >> tIdx) || tIdx < 1 || tIdx > trains.size()) {
        cout << "Некорректный номер поезда!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    auto &carriages = trains[tIdx - 1]->getCarriages();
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
        cin.clear();
        cin.ignore(10000, '\n');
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

    size_t trainIndex = 0;
    cout << "Выберите номер поезда для добавления вагона: ";
    if (!(cin >> trainIndex) || trainIndex < 1 || trainIndex > trains.size()) {
        cout << "\nНекорректный ввод!\n";
        cin.clear();
        cin.ignore(10000, '\n');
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
        cin.clear();
        cin.ignore(10000, '\n');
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

    *trains[trainIndex - 1] += newCarriage;
    cout << "Вагон успешно добавлен в поезд!\n";
}

static void handleAddTrain(vector<shared_ptr<Train>> &trains) {
    auto newTrain = make_shared<Train>();
    cin >> *newTrain;
    trains.push_back(newTrain);
    cout << "Поезд добавлен! (Всего поездов: " << trains.size() << ")\n";
}

static void handleDeleteCarriage(vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }

    cout << "\nВыберите номер поезда (от 1 до " << trains.size() << "): ";
    size_t tIdx = 0;
    if (!(cin >> tIdx) || tIdx < 1 || tIdx > trains.size()) {
        cout << "Некорректный номер поезда!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    const auto &train = trains[tIdx - 1];
    if (train->getCarriages().empty()) {
        cout << "В этом поезде нет вагонов для удаления!\n";
        return;
    }

    cout << "Введите номер вагона для удаления: ";
    int carNum = 0;
    if (!(cin >> carNum)) {
        cout << "Некорректный ввод!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    int removedCount = *train -= carNum;

    if (removedCount > 0) {
        cout << "Вагон №" << carNum << " успешно удален!\n";
    }
}

static void handleDeleteTrain(vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }

    cout << "\nВыберите номер поезда для удаления (от 1 до " << trains.size() << "): ";
    size_t idx = 0;
    if (!(cin >> idx) || idx < 1 || idx > trains.size()) {
        cout << "Некорректный номер поезда!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    trains.erase(trains.begin() + (idx - 1));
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
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }

    cout << "\nВыберите номер поезда (от 1 до " << trains.size() << "): ";
    size_t tIdx = 0;
    if (!(cin >> tIdx) || tIdx < 1 || tIdx > trains.size()) {
        cout << "Некорректный номер поезда!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cout << "\nПо какому критерию искать ПЕРВЫЙ вагон?\n"
         << "1. По номеру вагона\n"
         << "2. По типу вагона (подстрока)\n"
         << "3. По категории комфорта (подстрока)\n"
         << "Ваш выбор: ";

    int criterion = 0;
    if (!(cin >> criterion)) {
        cout << "Некорректный ввод!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    const auto &train = trains[tIdx - 1];
    const shared_ptr<Carriage> *found = nullptr;

    if (criterion == 1) {
        int num = 0;
        cout << "Введите номер вагона: ";
        if (!(cin >> num)) {
            cout << "Некорректный ввод!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }
        found = train->findCarriageIf(
            [num](const shared_ptr<Carriage> &c) { return c && c->getNumber() == num; });
        auto idx = train->findCarriageIndexIf(
            [num](const shared_ptr<Carriage> &c) { return c && c->getNumber() == num; });
        if (idx) {
            cout << "Индекс в коллекции: " << *idx << endl;
        }

    } else if (criterion == 2) {
        string sub;
        cout << "Введите подстроку типа: ";
        cin >> sub;
        found = train->findCarriageIf([sub](const shared_ptr<Carriage> &c) {
            return c && c->getType().find(sub) != string::npos;
        });

    } else if (criterion == 3) {
        string sub;
        cout << "Введите подстроку категории: ";
        cin >> sub;
        found = train->findCarriageIf([sub](const shared_ptr<Carriage> &c) {
            return c && c->getComfortCategory().find(sub) != string::npos;
        });

    } else {
        cout << "Неизвестный критерий.\n";
        return;
    }

    if (found) {
        cout << "\nНайден ПЕРВЫЙ вагон:\n" << **found << endl;
    } else {
        cout << "\nВагон, удовлетворяющий условию, не найден.\n";
    }
}

static void handleFindAllCarriages(const vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }

    cout << "\nВыберите номер поезда (от 1 до " << trains.size() << "): ";
    size_t tIdx = 0;
    if (!(cin >> tIdx) || tIdx < 1 || tIdx > trains.size()) {
        cout << "Некорректный номер поезда!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cout << "\nПо какому критерию искать ВСЕ вагоны?\n"
         << "1. По типу вагона (подстрока)\n"
         << "2. По категории комфорта (подстрока)\n"
         << "Ваш выбор: ";

    int criterion = 0;
    if (!(cin >> criterion)) {
        cout << "Некорректный ввод!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    const auto &train = trains[tIdx - 1];
    Collection<shared_ptr<Carriage>> result;

    if (criterion == 1) {
        string sub;
        cout << "Введите подстроку типа: ";
        cin >> sub;
        result = filter(train->getCarriages(), [sub](const shared_ptr<Carriage> &c) {
            return c && c->getType().find(sub) != string::npos;
        });

    } else if (criterion == 2) {
        string sub;
        cout << "Введите подстроку категории: ";
        cin >> sub;
        result = filter(train->getCarriages(), [sub](const shared_ptr<Carriage> &c) {
            return c && c->getComfortCategory().find(sub) != string::npos;
        });

    } else {
        cout << "Неизвестный критерий.\n";
        return;
    }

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

static void handleGroupTrainsByType(const vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }

    map<string, vector<string>> groups;
    for (const auto &train : trains) {
        set<string> typesInTrain;
        for (const auto &c : train->getCarriages()) {
            typesInTrain.insert(c->getType());
        }
        for (const auto &type : typesInTrain) {
            groups[type].push_back(train->getDriver());
        }
    }

    cout << "\nГруппировка поездов по типам вагонов:\n";
    for (const auto &[type, drivers] : groups) {
        cout << "Тип [" << type << "] есть в поездах машинистов: ";
        for (size_t i = 0; i < drivers.size(); ++i) {
            cout << drivers[i] << (i + 1 < drivers.size() ? ", " : "");
        }
        cout << "\n";
    }
}

static void handleTopNTrains(const vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }

    int n = 0;
    cout << "Введите N: ";
    cin >> n;

    vector<shared_ptr<Train>> sorted = trains;
    sort(sorted.begin(), sorted.end(), [](const shared_ptr<Train> &a, const shared_ptr<Train> &b) {
        int seatsA = 0;
        int seatsB = 0;
        for (const auto &c : a->getCarriages())
            seatsA += c->calculateTotalSeats();
        for (const auto &c : b->getCarriages())
            seatsB += c->calculateTotalSeats();
        return seatsA > seatsB;
    });

    cout << "\nТоп-" << min(n, (int)sorted.size()) << " поездов по общей вместимости:\n";
    for (int i = 0; i < n && i < sorted.size(); ++i) {
        int totalSeats = 0;
        for (const auto &c : sorted[i]->getCarriages())
            totalSeats += c->calculateTotalSeats();
        cout << i + 1 << ". " << sorted[i]->getDriver() << " — " << totalSeats << " мест\n";
    }
}

static void handleCountTrainsWithType(const vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }

    string sub;
    cout << "Введите тип вагона (подстроку): ";
    cin >> sub;

    int count = count_if(trains.begin(), trains.end(), [&sub](const shared_ptr<Train> &t) {
        return t->findCarriageIf([&sub](const shared_ptr<Carriage> &c) {
            return c && c->getType().find(sub) != string::npos;
        }) != nullptr;
    });

    cout << "Количество поездов с вагоном типа \"" << sub << "\": " << count << "\n";
}

static void handleMinMaxSeats(const vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }

    auto getTotalSeats = [](const shared_ptr<Train> &t) {
        int total = 0;
        for (const auto &c : t->getCarriages())
            total += c->calculateTotalSeats();
        return total;
    };

    auto minIt = min_element(trains.begin(), trains.end(),
                             [&](const shared_ptr<Train> &a, const shared_ptr<Train> &b) {
                                 return getTotalSeats(a) < getTotalSeats(b);
                             });

    auto maxIt = max_element(trains.begin(), trains.end(),
                             [&](const shared_ptr<Train> &a, const shared_ptr<Train> &b) {
                                 return getTotalSeats(a) < getTotalSeats(b);
                             });

    cout << "Минимум мест: " << getTotalSeats(*minIt) << " (машинист " << (*minIt)->getDriver()
         << ")\n";
    cout << "Максимум мест: " << getTotalSeats(*maxIt) << " (машинист " << (*maxIt)->getDriver()
         << ")\n";
}

static void handleFindUniqueCarriageTypes(const vector<shared_ptr<Train>> &trains) {
    set<string> uniqueTypes;
    for (const auto &t : trains) {
        for (const auto &c : t->getCarriages()) {
            uniqueTypes.insert(c->getType());
        }
    }

    cout << "\nУникальные типы вагонов в системе:\n";
    for (const auto &type : uniqueTypes) {
        cout << " - " << type << "\n";
    }
}

static void handleAverageCapacity(const vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << "\nСписок поездов пуст.\n";
        return;
    }

    int totalSeats = 0;
    for_each(trains.begin(), trains.end(), [&totalSeats](const shared_ptr<Train> &t) {
        for (const auto &c : t->getCarriages())
            totalSeats += c->calculateTotalSeats();
    });

    double avg = static_cast<double>(totalSeats) / trains.size();
    cout << "Средняя вместимость поезда: " << avg << " мест\n";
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
            cin.clear();
            cin.ignore(10000, '\n');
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
                handleGroupTrainsByType(trains);
                break;
            case 8:
                handleTopNTrains(trains);
                break;
            case 9:
                handleCountTrainsWithType(trains);
                break;
            case 10:
                handleMinMaxSeats(trains);
                break;
            case 11:
                handleFindUniqueCarriageTypes(trains);
                break;
            case 12:
                handleAverageCapacity(trains);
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
            FileManager::logEvent("Ошибка: " + string(e.what()));
            cout << "\n[!] Ошибка файла: " << e.what() << endl;
        } catch (const InvalidDataException &e) {
            FileManager::logEvent("Ошибка: " + string(e.what()));
            cout << "\n[!] Ошибка данных: " << e.what() << endl;
        } catch (const ObjectNotFoundException &e) {
            FileManager::logEvent("Ошибка: " + string(e.what()));
            cout << "\n[!] Объект не найден: " << e.what() << endl;
        } catch (const DuplicateIdException &e) {
            FileManager::logEvent("Ошибка: " + string(e.what()));
            cout << "\n[!] Дубликат идентификатора: " << e.what() << endl;
        } catch (const LimitExceededException &e) {
            FileManager::logEvent("Ошибка: " + string(e.what()));
            cout << "\n[!] Нарушение ограничения: " << e.what() << endl;
        } catch (const InvalidOperationException &e) {
            FileManager::logEvent("Ошибка: " + string(e.what()));
            cout << "\n[!] Недопустимая операция: " << e.what() << endl;
        } catch (const IndexOutOfRangeException &e) {
            FileManager::logEvent("Ошибка: " + string(e.what()));
            cout << "\n[!] Выход за пределы: " << e.what() << endl;
        } catch (const std::exception &e) {
            FileManager::logEvent("Критическая ошибка: " + string(e.what()));
            cout << "\n[!] Непредвиденная ошибка: " << e.what() << endl;
        }
    } while (choice != 0);

    return 0;
}