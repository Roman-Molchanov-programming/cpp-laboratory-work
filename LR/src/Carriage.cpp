#include "../headers/Carriage.h"
#include "../headers/Exceptions/InvalidDataException.h"

using namespace std;

Carriage::Carriage() : type("Неизвестно"), number(1) {
}

Carriage::Carriage(string_view carriageType, int carriageNumber)
    : type(carriageType), number(carriageNumber) {
    if (type.empty()) {
        throw InvalidDataException("Тип вагона не может быть пустым!");
    }
    if (number <= 0) {
        throw InvalidDataException("Номер вагона должен быть положительным!");
    }
}

string Carriage::getType() const {
    return type;
}
int Carriage::getNumber() const {
    return number;
}

void Carriage::setType(string_view newType) {
    if (newType.empty()) {
        throw InvalidDataException("Тип вагона не может быть пустым!");
    }
    type = newType;
}
void Carriage::setNumber(int newNumber) {
    if (newNumber <= 0) {
        throw InvalidDataException("Номер вагона должен быть положительным!");
    }
    number = newNumber;
}