#pragma once
#include "Train.h"
#include <fstream>
#include <memory>
#include <string>
#include <vector>

class FileManager {
  private:
    static std::shared_ptr<Carriage> loadCarriage(std::ifstream &file);
    static std::shared_ptr<Train> loadTrain(std::ifstream &file);

  public:
    static void saveToFile(const std::vector<std::shared_ptr<Train>> &trains);
    static void loadFromFile(std::vector<std::shared_ptr<Train>> &trains);
    static void logEvent(const std::string &message);
    static void generateReport(const std::vector<std::shared_ptr<Train>> &trains);
};