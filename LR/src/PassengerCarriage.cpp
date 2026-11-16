#include "../headers/PassengerCarriage.h"
#include "../headers/Exceptions/InvalidDataException.h"

using namespace std;

PassengerCarriage::PassengerCarriage() : Carriage("Пассажирский", 1), lowerSeats(0), upperSeats(0) {
}

PassengerCarriage::PassengerCarriage(string_view carriageType, int carriageNumber, int lower,
                                     int upper)
    : Carriage(carriageType, carriageNumber), lowerSeats(lower), upperSeats(upper) {
    if (lower < 0 || upper < 0) {
        throw InvalidDataException("Количество мест не может быть отрицательным!");
    }
}

int PassengerCarriage::getLowerSeats() const {
    return lowerSeats;
}
int PassengerCarriage::getUpperSeats() const {
    return upperSeats;
}

void PassengerCarriage::setLowerSeats(int lower) {
    if (lower < 0) {
        throw InvalidDataException("Количество нижних мест не может быть отрицательным!");
    }
    lowerSeats = lower;
}
void PassengerCarriage::setUpperSeats(int upper) {
    if (upper < 0) {
        throw InvalidDataException("Количество верхних мест не может быть отрицательным!");
    }
    upperSeats = upper;
}

void PassengerCarriage::inputVirtualData(istream &is) {
    cout << "Введите номер вагона: ";
    int inputNum = 0;
    while (!(is >> inputNum)) {
        cout << "Ошибка формата! Введите числовой номер: ";
        is.clear();
        is.ignore(10000, '\n');
    }
    if (inputNum <= 0) {
        throw InvalidDataException("Номер вагона должен быть положительным!");
    }
    setNumber(inputNum);

    cout << "Введите количество нижних мест: ";
    int lower = 0;
    while (!(is >> lower)) {
        cout << "Ошибка формата! Введите число: ";
        is.clear();
        is.ignore(10000, '\n');
    }
    if (lower < 0) {
        throw InvalidDataException("Количество нижних мест не может быть отрицательным!");
    }
    lowerSeats = lower;

    cout << "Введите количество верхних мест: ";
    int upper = 0;
    while (!(is >> upper)) {
        cout << "Ошибка формата! Введите число: ";
        is.clear();
        is.ignore(10000, '\n');
    }
    if (upper < 0) {
        throw InvalidDataException("Количество верхних мест не может быть отрицательным!");
    }
    upperSeats = upper;

    is.ignore(10000, '\n');
}