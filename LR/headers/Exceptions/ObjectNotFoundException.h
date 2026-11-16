#pragma once

#include "BaseException.h"

class ObjectNotFoundException : public BaseException {
  public:
    explicit ObjectNotFoundException(std::string msg) : BaseException(std::move(msg)) {
    }
};