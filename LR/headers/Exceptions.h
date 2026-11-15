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

class InvalidDataException : public BaseException {
  public:
    explicit InvalidDataException(std::string msg) : BaseException(std::move(msg)) {
    }
};

class ObjectNotFoundException : public BaseException {
  public:
    explicit ObjectNotFoundException(std::string msg) : BaseException(std::move(msg)) {
    }
};

class DuplicateIdException : public BaseException {
  public:
    explicit DuplicateIdException(std::string msg) : BaseException(std::move(msg)) {
    }
};

class LimitExceededException : public BaseException {
  public:
    explicit LimitExceededException(std::string msg) : BaseException(std::move(msg)) {
    }
};

class InvalidOperationException : public BaseException {
  public:
    explicit InvalidOperationException(std::string msg) : BaseException(std::move(msg)) {
    }
};

class IndexOutOfRangeException : public BaseException {
  public:
    explicit IndexOutOfRangeException(std::string msg) : BaseException(std::move(msg)) {
    }
};