#pragma once

#include <exception>
#include <string>
#include <utility>

class BaseException : public std::exception {
  protected:
    std::string message;

  public:
    explicit BaseException(std::string msg);
    const char *what() const noexcept override;
};  