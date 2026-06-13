#include "product.hpp"
#include <iomanip>
#include <sstream>

Product::Product(int product_id, const std::string& name, double price, int stock,
                 const std::string& category)
    : product_id_(product_id), name_(name), price_(price), stock_(stock),
      category_(category) {}

int Product::getProductId() const { return product_id_; }

const std::string& Product::getName() const { return name_; }

double Product::getPrice() const { return price_; }

int Product::getStock() const { return stock_; }

const std::string& Product::getCategory() const { return category_; }

void Product::setStock(int stock) { stock_ = stock; }

void Product::reduceStock(int quantity) {
    if (quantity > stock_) {
        stock_ = 0;
    } else {
        stock_ -= quantity;
    }
}

void Product::displayInfo() const {
    std::cout << std::left << std::setw(6) << product_id_
              << std::setw(25) << name_
              << std::fixed << std::setprecision(2) << std::setw(10) << price_
              << std::setw(8) << stock_
              << std::setw(14) << category_
              << getDescription() << '\n';
}

bool Product::operator<(const Product& other) const {
    return price_ < other.price_;
}

bool Product::operator==(const Product& other) const {
    return product_id_ == other.product_id_;
}

bool Product::operator!=(const Product& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Product& product) {
    os << "[" << product.product_id_ << "] " << product.name_
       << " - $" << std::fixed << std::setprecision(2) << product.price_;
    return os;
}
