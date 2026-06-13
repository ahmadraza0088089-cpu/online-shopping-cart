#include "electronics.hpp"
#include <sstream>

Electronics::Electronics(int product_id, const std::string& name, double price, int stock,
                         int warranty_years, const std::string& brand)
    : Product(product_id, name, price, stock, "Electronics"),
      warranty_years_(warranty_years), brand_(brand) {}

int Electronics::getWarrantyYears() const { return warranty_years_; }

const std::string& Electronics::getBrand() const { return brand_; }

std::string Electronics::getDescription() const {
    std::ostringstream oss;
    oss << "Brand: " << brand_ << ", Warranty: " << warranty_years_ << " year(s)";
    return oss.str();
}

void Electronics::displayInfo() const {
    Product::displayInfo();
}
