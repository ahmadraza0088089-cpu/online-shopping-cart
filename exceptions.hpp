#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP

#include <exception>
#include <string>

class OutOfStockError : public std::exception {
private:
    std::string message_;

public:
    explicit OutOfStockError(const std::string& message) : message_(message) {}
    const char* what() const noexcept override { return message_.c_str(); }
};

class InvalidCouponError : public std::exception {
private:
    std::string message_;

public:
    explicit InvalidCouponError(const std::string& message) : message_(message) {}
    const char* what() const noexcept override { return message_.c_str(); }
};

#endif
