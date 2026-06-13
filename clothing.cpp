#include "clothing.hpp"
#include <sstream>

Clothing::Clothing(int product_id, const std::string& name, double price, int stock,
                   const std::string& size, const std::string& material)
    : Product(product_id, name, price, stock, "Clothing"),
      size_(size), material_(material) {}

const std::string& Clothing::getSize() const { return size_; }

const std::string& Clothing::getMaterial() const { return material_; }

std::string Clothing::getDescription() const {
    std::ostringstream oss;
    oss << "Size: " << size_ << ", Material: " << material_;
    return oss.str();
}

void Clothing::displayInfo() const {
    Product::displayInfo();
}
