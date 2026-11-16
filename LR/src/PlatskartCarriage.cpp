#include "../headers/PlatskartCarriage.h"
#include "../headers/Exceptions/InvalidDataException.h"

using namespace std;

PlatskartCarriage::PlatskartCarriage() : PassengerCarriage("Плацкарт", 1, 18, 18) {
}

PlatskartCarriage::PlatskartCarriage(int carriageNumber)
    : PassengerCarriage("Плацкарт", carriageNumber, 18, 18) {
}

PlatskartCarriage::PlatskartCarriage(int carriageNumber, int sideSeats)
    : PassengerCarriage("Плацкарт", carriageNumber, 18, 18), sideLowerSeats(sideSeats / 2),
      sideUpperSeats(sideSeats - (sideSeats / 2)) {
    if (sideSeats < 0) {
        throw InvalidDataException("Количество боковых мест не может быть отрицательным!");
    }
}

PlatskartCarriage::PlatskartCarriage(int carriageNumber, int lower, int upper, int sideLower,
                                     int sideUpper)
    : PassengerCarriage("Плацкарт", carriageNumber, lower, upper), sideLowerSeats(sideLower),
      sideUpperSeats(sideUpper) {
    if (sideLower < 0 || sideUpper < 0) {
        throw InvalidDataException("Количество боковых мест не может быть отрицательным!");
    }
}

int PlatskartCarriage::getSideLowerSeats() const {
    return sideLowerSeats;
}
int PlatskartCarriage::getSideUpperSeats() const {
    return sideUpperSeats;
}

void PlatskartCarriage::setSideLowerSeats(int sideLower) {
    if (sideLower < 0) {
        throw InvalidDataException("Количество боковых нижних мест не может быть отрицательным!");
    }
    sideLowerSeats = sideLower;
}
void PlatskartCarriage::setSideUpperSeats(int sideUpper) {
    if (sideUpper < 0) {
        throw InvalidDataException("Количество боковых верхних мест не может быть отрицательным!");
    }
    sideUpperSeats = sideUpper;
}

string PlatskartCarriage::getComfortCategory() const {
    return "Стандарт (Плацкарт)";
}

int PlatskartCarriage::calculateTotalSeats() const {
    return getLowerSeats() + getUpperSeats() + sideLowerSeats + sideUpperSeats;
}

void PlatskartCarriage::printVirtualInfo(ostream &os) const {
    os << "  Вагон Плацкарт №" << getNumber() << " | Категория: " << getComfortCategory()
       << " | Всего мест: " << calculateTotalSeats() << " (Основные: " << getLowerSeats() << "/"
       << getUpperSeats() << ", Боковые: " << sideLowerSeats << "/" << sideUpperSeats << ")";
}

void PlatskartCarriage::inputVirtualData(istream &is) {
    PassengerCarriage::inputVirtualData(is);

    cout << "Введите количество боковых нижних мест: ";
    int sl = 0;
    while (!(is >> sl)) {
        cout << "Ошибка формата! Введите число: ";
        is.clear();
        is.ignore(10000, '\n');
    }
    if (sl < 0) {
        throw InvalidDataException("Количество боковых нижних мест не может быть отрицательным!");
    }
    sideLowerSeats = sl;

    cout << "Введите количество боковых верхних мест: ";
    int su = 0;
    while (!(is >> su)) {
        cout << "Ошибка формата! Введите число: ";
        is.clear();
        is.ignore(10000, '\n');
    }
    if (su < 0) {
        throw InvalidDataException("Количество боковых верхних мест не может быть отрицательным!");
    }
    sideUpperSeats = su;

    is.ignore(10000, '\n');
}