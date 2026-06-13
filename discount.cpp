#include "discount.hpp"
#include "exceptions.hpp"
#include <algorithm>
#include <iostream>
#include <iomanip>

Discount::Discount(const std::string& code, const std::string& type, double value, bool active)
    : code_(code), type_(type), value_(value), active_(active) {}

const std::string& Discount::getCode() const { return code_; }

const std::string& Discount::getType() const { return type_; }

double Discount::getValue() const { return value_; }

bool Discount::isValid() const { return active_; }

double Discount::apply(double total) const {
    if (!isValid()) {
        throw InvalidCouponError("Coupon '" + code_ + "' is no longer valid.");
    }
    if (total <= 0) {
        return 0.0;
    }

    if (type_ == "percent") {
        double discount = total * (value_ / 100.0);
        return std::min(discount, total);
    }
    if (type_ == "flat") {
        return std::min(value_, total);
    }

    throw InvalidCouponError("Unknown discount type for coupon '" + code_ + "'.");
}

void Discount::displayInfo() const {
    std::cout << "  Code: " << code_ << " | Type: " << type_
              << " | Value: " << std::fixed << std::setprecision(2) << value_
              << " | Status: " << (active_ ? "Active" : "Inactive") << '\n';
}
