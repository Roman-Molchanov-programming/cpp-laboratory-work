#include "../headers/CompartmentCarriage.h"
#include "../headers/Exceptions/BaseException.h"
#include "../headers/Exceptions/DuplicateIdException.h"
#include "../headers/Exceptions/IndexOutOfRangeException.h"
#include "../headers/Exceptions/InvalidDataException.h"
#include "../headers/Exceptions/InvalidOperationException.h"
#include "../headers/Exceptions/LimitExceededException.h"
#include "../headers/Exceptions/ObjectNotFoundException.h"
#include "../headers/PlatskartCarriage.h"
#include "../headers/SeatingCarriage.h"
#include "../headers/Train.h"
#include <Windows.h>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

static void printMenu() {
    cout << endl << "========== МЕНЮ ==========" << endl;
    cout << "1. Показать информацию о поездах" << endl;
    cout << "2. Показать вагоны поезда" << endl;
    cout << "3. Изменить данные поезда" << endl;
    cout << "4. Изменить данные вагона" << endl;
    cout << "5. Добавить вагон в поезд (используя +=)" << endl;
    cout << "6. Добавить новый поезд (используя >>)" << endl;
    cout << "7. Удалить вагон из поезда (используя -=)" << endl;
    cout << "8. Удалить поезд из системы" << endl;
    cout << "9. Сравнить поезда по загрузке и вместимости" << endl;
    cout << "10. Демонстрация работы шаблонного класса Collection<T>" << endl;
    cout << "11. Найти ПЕРВЫЙ вагон в поезде (findIf)" << endl;
    cout << "12. Найти ВСЕ вагоны в поезде (filter)" << endl;
    cout << "0. Выход" << endl;
    cout << "===========================" << endl;
    cout << "Выберите пункт меню: ";
}

static void handlePrintAll(const vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << endl << "Список поездов пуст." << endl;
        return;
    }
    for (size_t i = 0; i < trains.size(); ++i) {
        cout << endl << "--- Поезд №" << (i + 1) << " ---";
        cout << *trains[i];
    }
}

static void handlePrintCarriages(const vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << endl << "Список поездов пуст." << endl;
        return;
    }
    cout << endl << "Выберите номер поезда (от 1 до " << trains.size() << "): ";
    size_t idx = 0;
    if (!(cin >> idx) || idx < 1 || idx > trains.size()) {
        cout << "Некорректный номер поезда!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    const auto &carriages = trains[idx - 1]->getCarriages();
    cout << "Вагоны выбранного поезда:" << endl;
    if (carriages.empty()) {
        cout << "  (Вагоны отсутствуют)" << endl;
    } else {
        for (const auto &c : carriages) {
            cout << *c << endl;
        }
    }
}

static void handleEditTrain(vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << endl << "Список поездов пуст." << endl;
        return;
    }
    cout << endl << "Выберите номер поезда для редактирования (от 1 до " << trains.size() << "): ";
    size_t idx = 0;
    if (!(cin >> idx) || idx < 1 || idx > trains.size()) {
        cout << "Некорректный номер поезда!" << endl;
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
    cout << "Данные поезда успешно обновлены!" << endl;
}

static void handleEditCarriage(vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << endl << "Список поездов пуст." << endl;
        return;
    }
    cout << endl << "Выберите номер поезда (от 1 до " << trains.size() << "): ";
    size_t tIdx = 0;
    if (!(cin >> tIdx) || tIdx < 1 || tIdx > trains.size()) {
        cout << "Некорректный номер поезда!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    auto &carriages = trains[tIdx - 1]->getCarriages();
    if (carriages.empty()) {
        cout << "У выбранного поезда нет вагонов!" << endl;
        return;
    }

    cout << "Доступные вагоны:" << endl;
    for (size_t i = 0; i < carriages.size(); ++i) {
        cout << i + 1 << ". " << *carriages[i] << endl;
    }
    cout << "Выберите номер вагона для изменения (от 1 до " << carriages.size() << "): ";
    size_t cIdx = 0;
    if (!(cin >> cIdx) || cIdx < 1 || cIdx > carriages.size()) {
        cout << "Некорректный номер вагона!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cin >> *carriages[cIdx - 1];
    cout << "Данные вагона успешно обновлены!" << endl;
}

static void handleAddCarriage(vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << endl << "В системе нет ни одного поезда! Сначала создайте поезд." << endl;
        return;
    }

    cout << endl << "Доступные поезда:" << endl;
    for (size_t i = 0; i < trains.size(); ++i) {
        cout << i + 1 << ". Поезд машиниста " << trains[i]->getDriver() << endl;
    }

    size_t trainIndex = 0;
    cout << "Выберите номер поезда для добавления вагона: ";
    if (!(cin >> trainIndex) || trainIndex < 1 || trainIndex > trains.size()) {
        cout << endl << "Некорректный ввод!" << endl;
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
    cout << "Вагон успешно добавлен в поезд!" << endl;
}

static void handleAddTrain(vector<shared_ptr<Train>> &trains) {
    auto newTrain = make_shared<Train>();
    cin >> *newTrain;
    trains.push_back(newTrain);
    cout << "Поезд добавлен! (Всего поездов: " << trains.size() << ")" << endl;
}

static void handleDeleteCarriage(vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << endl << "Список поездов пуст." << endl;
        return;
    }

    cout << endl << "Выберите номер поезда (от 1 до " << trains.size() << "): ";
    size_t tIdx = 0;
    if (!(cin >> tIdx) || tIdx < 1 || tIdx > trains.size()) {
        cout << "Некорректный номер поезда!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    const auto &train = trains[tIdx - 1];
    if (train->getCarriages().empty()) {
        cout << "В этом поезде нет вагонов для удаления!" << endl;
        return;
    }

    cout << "Введите номер вагона для удаления: ";
    int carNum = 0;
    if (!(cin >> carNum)) {
        cout << "Некорректный ввод!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    int removedCount = *train -= carNum;

    if (removedCount > 0) {
        cout << "Вагон №" << carNum << " успешно удален!" << endl;
    }
}

static void handleDeleteTrain(vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << endl << "Список поездов пуст." << endl;
        return;
    }

    cout << endl << "Выберите номер поезда для удаления (от 1 до " << trains.size() << "): ";
    size_t idx = 0;
    if (!(cin >> idx) || idx < 1 || idx > trains.size()) {
        cout << "Некорректный номер поезда!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    trains.erase(trains.begin() + (idx - 1));
    cout << "Поезд успешно удален из системы!" << endl;
}

static void handleCompareTrains(const vector<shared_ptr<Train>> &trains) {
    if (trains.size() < 2) {
        cout << "\nДля сравнения требуется как минимум 2 поезда в системе!" << endl;
        return;
    }

    cout << "\n--- Сравнение поездов №1 и №2 ---" << endl;
    if (*trains[0] == *trains[1]) {
        cout << "Поезда полностью идентичны (машинист, лимит и состав вагонов)!" << endl;
    } else {
        cout << "Поезда различаются." << endl;
    }

    if (*trains[0] < *trains[1]) {
        cout << "Поезд №1 содержит МЕНЬШЕ вагонов, чем Поезд №2." << endl;
    } else if (*trains[0] > *trains[1]) {
        cout << "Поезд №1 содержит БОЛЬШЕ вагонов, чем Поезд №2." << endl;
    } else {
        cout << "Поезда одинаковы по количеству вагонов." << endl;
    }

    if (compareTrainCapacity(*trains[0], *trains[1])) {
        cout << "[Дружественная функция] Максимальная вместимость поездов совпадает!" << endl;
    } else {
        cout << "[Дружественная функция] Максимальная вместимость поездов различается." << endl;
    }
}

static void handleDemonstrateTemplates(const vector<shared_ptr<Train>> &trains) {
    cout << "\n=== ДЕМОНСТРАЦИЯ ШАБЛОНА Collection<T> ===" << endl;

    Collection<shared_ptr<Train>> trainCol;
    for (const auto &t : trains) {
        trainCol.add(t);
    }
    cout << "\n1. Коллекция поездов (Collection<shared_ptr<Train>>):" << endl;
    trainCol.print();

    Collection<shared_ptr<Carriage>> carriageCol;
    for (const auto &t : trains) {
        for (const auto &c : t->getCarriages()) {
            carriageCol.add(c);
        }
    }

    cout << "\n2. Коллекция всех вагонов в системе (Collection<shared_ptr<Carriage>>):" << endl;
    if (carriageCol.empty()) {
        cout << "(Нет вагонов)" << endl;
    } else {
        carriageCol.print();
    }
    cout << endl;
}

static shared_ptr<Train> selectTrain(const vector<shared_ptr<Train>> &trains,
                                     const string &prompt) {
    cout << endl << prompt << " (от 1 до " << trains.size() << "): ";
    size_t idx = 0;
    if (!(cin >> idx) || idx < 1 || idx > trains.size()) {
        cout << "Некорректный номер поезда!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return nullptr;
    }
    return trains[idx - 1];
}

static int readIntPrompt(const string &prompt) {
    cout << prompt;
    int value = 0;
    if (!(cin >> value)) {
        cout << "Некорректный ввод!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return -1;
    }
    return value;
}

static string readStringPrompt(const string &prompt) {
    cout << prompt;
    string value;
    cin >> value;
    return value;
}

static function<bool(const shared_ptr<Carriage> &)> makeCarriagePredicate(int criterion) {
    if (criterion == 1) {
        int num = readIntPrompt("Введите номер вагона: ");
        if (num < 0) {
            return nullptr;
        }
        return [num](const shared_ptr<Carriage> &c) { return c && c->getNumber() == num; };
    }
    if (criterion == 2) {
        string sub = readStringPrompt("Введите подстроку типа: ");
        return [sub](const shared_ptr<Carriage> &c) {
            return c && c->getType().find(sub) != string::npos;
        };
    }
    if (criterion == 3) {
        string sub = readStringPrompt("Введите подстроку категории: ");
        return [sub](const shared_ptr<Carriage> &c) {
            return c && c->getComfortCategory().find(sub) != string::npos;
        };
    }
    cout << "Неизвестный критерий." << endl;
    return nullptr;
}

static void handleFindFirstCarriage(const vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << endl << "Список поездов пуст." << endl;
        return;
    }
    auto train = selectTrain(trains, "Выберите номер поезда");
    if (!train) {
        return;
    }

    cout << "\nПо какому критерию искать ПЕРВЫЙ вагон?\n"
         << "1. По номеру вагона\n"
         << "2. По типу вагона (подстрока)\n"
         << "3. По категории комфорта (подстрока)\n"
         << "Ваш выбор: ";
    int criterion = 0;
    if (!(cin >> criterion)) {
        cout << "Некорректный ввод!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    auto predicate = makeCarriagePredicate(criterion);
    if (!predicate) {
        return;
    }

    const shared_ptr<Carriage> *found = train->findCarriageIf(predicate);
    if (criterion == 1) {
        auto idx = train->findCarriageIndexIf(predicate);
        if (idx) {
            cout << "Индекс в коллекции: " << *idx << endl;
        }
    }

    if (found) {
        cout << "\n✅ Найден ПЕРВЫЙ вагон:\n" << **found << endl;
    } else {
        cout << "\n❌ Вагон, удовлетворяющий условию, не найден." << endl;
    }
}

static void handleFindAllCarriages(const vector<shared_ptr<Train>> &trains) {
    if (trains.empty()) {
        cout << endl << "Список поездов пуст." << endl;
        return;
    }
    auto train = selectTrain(trains, "Выберите номер поезда");
    if (!train) {
        return;
    }

    cout << "\nПо какому критерию искать ВСЕ вагоны?\n"
         << "1. По типу вагона (подстрока)\n"
         << "2. По категории комфорта (подстрока)\n"
         << "Ваш выбор: ";
    int criterion = 0;
    if (!(cin >> criterion)) {
        cout << "Некорректный ввод!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    function<bool(const shared_ptr<Carriage> &)> predicate;
    if (criterion == 1) {
        string sub = readStringPrompt("Введите подстроку типа: ");
        predicate = [sub](const shared_ptr<Carriage> &c) {
            return c && c->getType().find(sub) != string::npos;
        };
    } else if (criterion == 2) {
        string sub = readStringPrompt("Введите подстроку категории: ");
        predicate = [sub](const shared_ptr<Carriage> &c) {
            return c && c->getComfortCategory().find(sub) != string::npos;
        };
    } else {
        cout << "Неизвестный критерий." << endl;
        return;
    }

    Collection<shared_ptr<Carriage>> result = filter(train->getCarriages(), predicate);

    if (result.empty()) {
        cout << "\n❌ Вагоны, удовлетворяющие условию, не найдены." << endl;
    } else {
        cout << "\n✅ Найдено вагонов: " << result.size() << endl;
        for (const auto &c : result) {
            cout << *c << endl;
        }
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    auto carriage1 = make_shared<CompartmentCarriage>(101, 18, 18);
    auto carriage2 = make_shared<PlatskartCarriage>(102, 18);
    auto carriage3 = make_shared<SeatingCarriage>(201, 25);

    auto train1 = make_shared<Train>("Молчанов Р.А.", 3);
    auto train2 = make_shared<Train>("Скиба И.Г.", 2);

    *train1 += carriage1;
    *train1 += carriage2;

    *train2 += carriage3;

    vector<shared_ptr<Train>> trains = {train1, train2};

    int choice = -1;

    do {
        printMenu();
        if (!(cin >> choice)) {
            cout << endl << "Ошибка! Введите целое число." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
            continue;
        }

        try {
            switch (choice) {
            case 1:
                handlePrintAll(trains);
                break;
            case 2:
                handlePrintCarriages(trains);
                break;
            case 3:
                handleEditTrain(trains);
                break;
            case 4:
                handleEditCarriage(trains);
                break;
            case 5:
                handleAddCarriage(trains);
                break;
            case 6:
                handleAddTrain(trains);
                break;
            case 7:
                handleDeleteCarriage(trains);
                break;
            case 8:
                handleDeleteTrain(trains);
                break;
            case 9:
                handleCompareTrains(trains);
                break;
            case 10:
                handleDemonstrateTemplates(trains);
                break;
            case 11:
                handleFindFirstCarriage(trains);
                break;
            case 12:
                handleFindAllCarriages(trains);
                break;
            case 0:
                cout << endl << "Завершение работы программы." << endl;
                break;
            default:
                cout << endl << "Неверный пункт меню, попробуйте снова!" << endl;
                break;
            }
        } catch (const LimitExceededException &e) {
            cout << "\n[!] Нарушение ограничения: " << e.what() << endl;
            cout << "Возврат в главное меню..." << endl;
        } catch (const IndexOutOfRangeException &e) {
            cout << "\n[!] Выход за пределы диапазона: " << e.what() << endl;
            cout << "Возврат в главное меню..." << endl;
        } catch (const InvalidOperationException &e) {
            cout << "\n[!] Недопустимая операция: " << e.what() << endl;
            cout << "Возврат в главное меню..." << endl;
        } catch (const DuplicateIdException &e) {
            cout << "\n[!] Дубликат идентификатора: " << e.what() << endl;
            cout << "Возврат в главное меню..." << endl;
        } catch (const ObjectNotFoundException &e) {
            cout << "\n[!] Объект не найден: " << e.what() << endl;
            cout << "Возврат в главное меню..." << endl;
        } catch (const InvalidDataException &e) {
            cout << "\n[!] Ошибка данных: " << e.what() << endl;
            cout << "Возврат в главное меню..." << endl;
        } catch (const std::exception &e) {
            cout << "\n[!] Непредвиденная ошибка: " << e.what() << endl;
            cout << "Возврат в главное меню..." << endl;
        }
    } while (choice != 0);

    return 0;
}