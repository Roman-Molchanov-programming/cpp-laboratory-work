#include "../headers/SeatingCarriage.h"
#include "../headers/Exceptions/InvalidDataException.h"

using namespace std;

SeatingCarriage::SeatingCarriage() : Carriage("Сидячий", 1) {
}

SeatingCarriage::SeatingCarriage(int carriageNumber) : Carriage("Сидячий", carriageNumber) {
}

SeatingCarriage::SeatingCarriage(int carriageNumber, int rows)
    : Carriage("Сидячий", carriageNumber), rowsCount(rows) {
    if (rows <= 0) {
        throw InvalidDataException("Количество рядов должно быть положительным!");
    }
}

SeatingCarriage::SeatingCarriage(int carriageNumber, int rows, int seatsInRow)
    : Carriage("Сидячий", carriageNumber), rowsCount(rows), seatsPerRow(seatsInRow) {
    if (rows <= 0 || seatsInRow <= 0) {
        throw InvalidDataException("Количество рядов и мест в ряду должно быть положительным!");
    }
}

int SeatingCarriage::getRowsCount() const {
    return rowsCount;
}
int SeatingCarriage::getSeatsPerRow() const {
    return seatsPerRow;
}

void SeatingCarriage::setRowsCount(int rows) {
    if (rows <= 0) {
        throw InvalidDataException("Количество рядов должно быть положительным!");
    }
    rowsCount = rows;
}
void SeatingCarriage::setSeatsPerRow(int seatsInRow) {
    if (seatsInRow <= 0) {
        throw InvalidDataException("Количество мест в ряду должно быть положительным!");
    }
    seatsPerRow = seatsInRow;
}

string SeatingCarriage::getComfortCategory() const {
    return "Эконом (Сидячий)";
}

int SeatingCarriage::calculateTotalSeats() const {
    return rowsCount * seatsPerRow;
}

void SeatingCarriage::printVirtualInfo(ostream &os) const {
    os << "  Вагон Сидячий №" << getNumber() << " | Категория: " << getComfortCategory()
       << " | Всего мест: " << calculateTotalSeats() << " (Рядов: " << rowsCount
       << ", Мест в ряду: " << seatsPerRow << ")";
}

void SeatingCarriage::inputVirtualData(istream &is) {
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

    cout << "Введите количество рядов кресел: ";
    int rows = 0;
    while (!(is >> rows)) {
        cout << "Ошибка формата! Введите число: ";
        is.clear();
        is.ignore(10000, '\n');
    }
    if (rows <= 0) {
        throw InvalidDataException("Количество рядов должно быть положительным!");
    }
    rowsCount = rows;

    cout << "Введите количество мест в ряду: ";
    int seats = 0;
    while (!(is >> seats)) {
        cout << "Ошибка формата! Введите число: ";
        is.clear();
        is.ignore(10000, '\n');
    }
    if (seats <= 0) {
        throw InvalidDataException("Количество мест в ряду должно быть положительным!");
    }
    seatsPerRow = seats;

    is.ignore(10000, '\n');
}