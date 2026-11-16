#pragma once

#include "BaseException.h"

class IndexOutOfRangeException : public BaseException {
  public:
    explicit IndexOutOfRangeException(std::string msg) : BaseException(std::move(msg)) {
    }
};