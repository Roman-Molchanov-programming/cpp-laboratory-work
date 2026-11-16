#pragma once

#include "BaseException.h"

class InvalidOperationException : public BaseException {
  public:
    explicit InvalidOperationException(std::string msg) : BaseException(std::move(msg)) {
    }
};