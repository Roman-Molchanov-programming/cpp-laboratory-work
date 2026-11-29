#include "../headers/FileManager.h"
#include "../headers/CompartmentCarriage.h"
#include "../headers/Config.h"
#include "../headers/Exceptions/FileOperationException.h"
#include "../headers/Exceptions/InvalidDataException.h"
#include "../headers/PlatskartCarriage.h"
#include "../headers/SeatingCarriage.h"
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

static string sanitize(const string &input) {
    string result = input;
    for (char &c : result) {
        if (c == '\n' || c == '\r') {
            c = ' ';
        }
    }
    return result;
}

void FileManager::saveToFile(const vector<shared_ptr<Train>> &trains) {
    ofstream file(DATA_FILE);
    if (!file.is_open()) {
        throw FileOperationException("Не удалось открыть файл для записи: " + DATA_FILE);
    }

    file << trains.size() << "\n";
    for (const auto &train : trains) {
        file << sanitize(train->getDriver()) << "\n";
        file << train->getMaxCarriages() << "\n";
        file << train->getCarriages().size() << "\n";

        for (const auto &c : train->getCarriages()) {
            if (auto comp = dynamic_pointer_cast<CompartmentCarriage>(c)) {
                file << "Compartment " << comp->getNumber() << " " << comp->getLowerSeats() << " "
                     << comp->getUpperSeats() << "\n";
            } else if (auto plat = dynamic_pointer_cast<PlatskartCarriage>(c)) {
                file << "Platskart " << plat->getNumber() << " " << plat->getLowerSeats() << " "
                     << plat->getUpperSeats() << " " << plat->getSideLowerSeats() << " "
                     << plat->getSideUpperSeats() << "\n";
            } else if (auto seat = dynamic_pointer_cast<SeatingCarriage>(c)) {
                file << "Seating " << seat->getNumber() << " " << seat->getRowsCount() << " "
                     << seat->getSeatsPerRow() << "\n";
            }
        }
    }
    file.close();
    if (!file) {
        throw FileOperationException("Ошибка при записи данных в файл!");
    }
    cout << "Данные успешно сохранены в " << DATA_FILE << endl;
}

void FileManager::loadFromFile(vector<shared_ptr<Train>> &trains) {
    ifstream file(DATA_FILE);
    if (!file.is_open()) {
        throw FileOperationException("Файл " + DATA_FILE + " не найден или не может быть открыт!");
    }

    vector<shared_ptr<Train>> loadedTrains;
    size_t trainCount = 0;
    if (!(file >> trainCount))
        throw FileOperationException("Ошибка чтения количества поездов!");

    file.ignore();

    for (size_t i = 0; i < trainCount; ++i) {
        string driver;
        int maxC = 0;
        int carCount = 0;

        getline(file, driver);
        if (!(file >> maxC) || !(file >> carCount)) {
            throw FileOperationException("Ошибка чтения данных поезда!");
        }
        file.ignore();

        auto train = make_shared<Train>(driver, maxC);

        for (int j = 0; j < carCount; ++j) {
            string type;
            int number;
            file >> type >> number;
            shared_ptr<Carriage> car;

            if (type == "Compartment") {
                int lo = 0;
                int up = 0;
                file >> lo >> up;
                car = make_shared<CompartmentCarriage>(number, lo, up);
            } else if (type == "Platskart") {
                int lo = 0;
                int up = 0;
                int slo = 0;
                int sup = 0;
                file >> lo >> up >> slo >> sup;
                car = make_shared<PlatskartCarriage>(number, lo, up, slo, sup);
            } else if (type == "Seating") {
                int r = 0;
                int s = 0;
                file >> r >> s;
                car = make_shared<SeatingCarriage>(number, r, s);
            } else {
                throw FileOperationException("Неизвестный тип вагона в файле: " + type);
            }

            *train += car;
            file.ignore();
        }
        loadedTrains.push_back(train);
    }

    trains = loadedTrains;
    cout << "Данные успешно загружены из " << DATA_FILE << endl;
}

void FileManager::logEvent(const string &message) {
    ofstream file(LOG_FILE, ios::app);
    if (!file.is_open()) {
        cerr << "Не удалось открыть файл журнала!" << endl;
        return;
    }

    auto now = chrono::system_clock::now();
    time_t time = chrono::system_clock::to_time_t(now);

    tm localTime{};
    localtime_s(&localTime, &time);

    stringstream ss;
    ss << put_time(&localTime, "%Y-%m-%d %H:%M:%S");

    file << "[" << ss.str() << "] " << sanitize(message) << "\n";
}

void FileManager::generateReport(const vector<shared_ptr<Train>> &trains) {
    ofstream file(REPORT_FILE);
    if (!file.is_open()) {
        throw FileOperationException("Не удалось создать файл отчета: " + REPORT_FILE);
    }

    file << "=== ТЕКСТОВЫЙ ОТЧЕТ ПО СИСТЕМЕ ===\n\n";
    file << "Общее количество поездов: " << trains.size() << "\n\n";

    int totalCarriages = 0;
    int totalSeats = 0;

    for (size_t i = 0; i < trains.size(); ++i) {
        file << "Поезд №" << (i + 1) << " | Машинист: " << sanitize(trains[i]->getDriver()) << "\n";
        file << "  Лимит вагонов: " << trains[i]->getMaxCarriages() << "\n";
        file << "  Вагонов сейчас: " << trains[i]->getCarriages().size() << "\n";

        for (const auto &c : trains[i]->getCarriages()) {
            totalCarriages++;
            totalSeats += c->calculateTotalSeats();
            file << "   - Вагон №" << c->getNumber() << " (" << sanitize(c->getType())
                 << "), мест: " << c->calculateTotalSeats() << "\n";
        }
        file << "\n";
    }

    file << "ИТОГО:\n";
    file << "Всего вагонов: " << totalCarriages << "\n";
    file << "Всего мест во всей системе: " << totalSeats << "\n";

    file.close();
    cout << "Текстовый отчет успешно создан в " << REPORT_FILE << endl;
}