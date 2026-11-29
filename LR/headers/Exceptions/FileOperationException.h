#pragma once
#include "BaseException.h"

class FileOperationException : public BaseException {
  public:
    explicit FileOperationException(std::string msg) : BaseException(std::move(msg)) {
    }
};