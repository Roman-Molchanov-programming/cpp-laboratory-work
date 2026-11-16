#pragma once

#include "BaseException.h"

class InvalidDataException : public BaseException {
  public:
    explicit InvalidDataException(std::string msg) : BaseException(std::move(msg)) {
    }
};