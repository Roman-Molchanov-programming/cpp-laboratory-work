#pragma once

#include "BaseException.h"

class DuplicateIdException : public BaseException {
  public:
    explicit DuplicateIdException(std::string msg) : BaseException(std::move(msg)) {
    }
};