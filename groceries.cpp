#include "groceries.hpp"
#include <sstream>

Groceries::Groceries(int product_id, const std::string& name, double price, int stock,
                     const std::string& expiry_date)
    : Product(product_id, name, price, stock, "Groceries"),
      expiry_date_(expiry_date) {}

const std::string& Groceries::getExpiryDate() const { return expiry_date_; }

std::string Groceries::getDescription() const {
    std::ostringstream oss;
    oss << "Expiry: " << expiry_date_;
    return oss.str();
}

void Groceries::displayInfo() const {
    Product::displayInfo();
}
