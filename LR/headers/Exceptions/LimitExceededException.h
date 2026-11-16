#pragma once

#include "BaseException.h"

class LimitExceededException : public BaseException {
  public:
    explicit LimitExceededException(std::string msg) : BaseException(std::move(msg)) {
    }
};