#pragma once
#include "Train.h"
#include <memory>
#include <string>
#include <vector>

class FileManager {
  public:
    static void saveToFile(const std::vector<std::shared_ptr<Train>> &trains);
    static void loadFromFile(std::vector<std::shared_ptr<Train>> &trains);
    static void logEvent(const std::string &message);
    static void generateReport(const std::vector<std::shared_ptr<Train>> &trains);
};