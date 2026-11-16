#pragma once

#include "Carriage.h"
#include "Collection.h"
#include "Exceptions/DuplicateIdException.h"
#include "Exceptions/InvalidDataException.h"
#include "Exceptions/InvalidOperationException.h"
#include "Exceptions/LimitExceededException.h"
#include "Exceptions/ObjectNotFoundException.h"
#include <compare>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

class Train {
  private:
    std::string driver;
    int maxCarriages;
    Collection<std::shared_ptr<Carriage>> carriages;

  public:
    Train();
    Train(std::string_view driverName, int maxCapacity);

    std::string getDriver() const;
    void setDriver(std::string_view newDriver);

    int getMaxCarriages() const;
    void setMaxCarriages(int newMaxCarriages);

    int getCurrentCarriageCount() const;
    Collection<std::shared_ptr<Carriage>> &getCarriages();
    const Collection<std::shared_ptr<Carriage>> &getCarriages() const;

    void inputData();
    bool addCarriage(const std::shared_ptr<Carriage> &carriage);
    void printInfo() const;

    template <typename Pred> const std::shared_ptr<Carriage> *findCarriageIf(Pred pred) const {
        return carriages.findIf(pred);
    }

    template <typename Pred> std::optional<std::size_t> findCarriageIndexIf(Pred pred) const {
        return carriages.findIndex(pred);
    }

    bool operator==(const Train &other) const;
    std::strong_ordering operator<=>(const Train &other) const;

    Train &operator+=(const std::shared_ptr<Carriage> &carriage);
    int operator-=(int carriageNumber);
    int operator-=(const std::shared_ptr<Carriage> &carriage);
    int operator-=(const Carriage &carriage);

    friend std::ostream &operator<<(std::ostream &os, const Train &train) {
        os << "\n---------------------------------------\n";
        os << "Информация о поезде:\n";
        os << "Машинист: " << train.driver << "\n";
        os << "Загрузка: " << train.carriages.size() << " из " << train.maxCarriages
           << " вагонов\n";
        os << "Состав поезда:\n";

        if (train.carriages.empty()) {
            os << "  (Вагоны отсутствуют)\n";
        } else {
            for (const auto &carriage : train.carriages) {
                os << *carriage << "\n";
            }
        }
        os << "---------------------------------------\n";
        return os;
    }

    friend std::istream &operator>>(std::istream &is, Train &train) {
        std::string inputDriver;
        int inputMaxC = 0;

        std::cout << "\n--- Настройка поезда ---\n";
        std::cout << "Введите ФИО машиниста: ";

        is >> std::ws;
        std::getline(is, inputDriver);
        train.setDriver(inputDriver);

        std::cout << "Введите максимальное количество вагонов: ";
        while (!(is >> inputMaxC) || inputMaxC <= 0) {
            std::cout << "Ошибка ввода! Введите число больше 0: ";
            is.clear();
            is.ignore(10000, '\n');
        }
        train.setMaxCarriages(inputMaxC);

        is.ignore(10000, '\n');
        return is;
    }

    friend bool compareTrainCapacity(const Train &t1, const Train &t2);
};