#include "../headers/Train.h"
#include "../headers/Exceptions/DuplicateIdException.h"
#include "../headers/Exceptions/InvalidDataException.h"
#include "../headers/Exceptions/InvalidOperationException.h"
#include "../headers/Exceptions/LimitExceededException.h"
#include "../headers/Exceptions/ObjectNotFoundException.h"
#include <algorithm>

using namespace std;

Train::Train() : driver("Неизвестно"), maxCarriages(10) {
}

Train::Train(string_view driverName, int maxCapacity)
    : driver(driverName), maxCarriages(maxCapacity) {
    if (driver.empty()) {
        throw InvalidDataException("ФИО машиниста не может быть пустым!");
    }
    if (maxCapacity <= 0) {
        throw InvalidDataException("Максимальное количество вагонов должно быть положительным!");
    }
}

string Train::getDriver() const {
    return driver;
}
void Train::setDriver(string_view newDriver) {
    if (newDriver.empty()) {
        throw InvalidDataException("ФИО машиниста не может быть пустым!");
    }
    driver = newDriver;
}

int Train::getMaxCarriages() const {
    return maxCarriages;
}
void Train::setMaxCarriages(int newMaxCarriages) {
    if (newMaxCarriages <= 0) {
        throw InvalidDataException("Лимит вагонов должен быть положительным!");
    }
    if (newMaxCarriages < getCurrentCarriageCount()) {
        throw LimitExceededException("Новый лимит не может быть меньше текущего числа вагонов!");
    }
    maxCarriages = newMaxCarriages;
}

int Train::getCurrentCarriageCount() const {
    return static_cast<int>(carriages.size());
}

Collection<shared_ptr<Carriage>> &Train::getCarriages() {
    return carriages;
}
const Collection<shared_ptr<Carriage>> &Train::getCarriages() const {
    return carriages;
}

void Train::inputData() {
    cin >> *this;
}

bool Train::addCarriage(const shared_ptr<Carriage> &carriage) {
    if (!carriage) {
        throw InvalidDataException("Нельзя добавить пустой вагон!");
    }

    if (carriages.size() >= static_cast<size_t>(maxCarriages)) {
        throw LimitExceededException("Превышен максимальный лимит вагонов в поезде!");
    }

    for (const auto &c : carriages) {
        if (c && c->getNumber() == carriage->getNumber()) {
            throw DuplicateIdException("Вагон с таким номером уже существует в этом поезде!");
        }
    }

    carriages.add(carriage);
    return true;
}

void Train::printInfo() const {
    cout << *this;
}

bool Train::operator==(const Train &other) const {
    if (driver != other.driver || carriages.size() != other.carriages.size()) {
        return false;
    }
    for (size_t i = 0; i < carriages.size(); ++i) {
        if (*carriages[i] != *other.carriages[i]) {
            return false;
        }
    }
    return true;
}

strong_ordering Train::operator<=>(const Train &other) const {
    return carriages.size() <=> other.carriages.size();
}

Train &Train::operator+=(const shared_ptr<Carriage> &carriage) {
    addCarriage(carriage);
    return *this;
}

int Train::operator-=(int carriageNumber) {
    if (carriages.empty()) {
        throw InvalidOperationException("Нельзя удалить вагон из пустого поезда!");
    }

    int removed =
        static_cast<int>(carriages.removeIf([carriageNumber](const shared_ptr<Carriage> &c) {
            return c && c->getNumber() == carriageNumber;
        }));

    if (removed == 0) {
        throw ObjectNotFoundException("Вагон с указанным номером не найден в поезде!");
    }

    return removed;
}

int Train::operator-=(const shared_ptr<Carriage> &carriage) {
    if (!carriage) {
        throw InvalidDataException("Нельзя удалить пустой вагон!");
    }
    return *this -= carriage->getNumber();
}

int Train::operator-=(const Carriage &carriage) {
    return *this -= carriage.getNumber();
}

bool compareTrainCapacity(const Train &t1, const Train &t2) {
    return t1.carriages.size() < t2.carriages.size();
}