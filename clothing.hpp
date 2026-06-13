#ifndef CLOTHING_HPP
#define CLOTHING_HPP

#include "product.hpp"
#include <string>

class Clothing : public Product {
private:
    std::string size_;
    std::string material_;

public:
    Clothing(int product_id, const std::string& name, double price, int stock,
             const std::string& size, const std::string& material);

    const std::string& getSize() const;
    const std::string& getMaterial() const;

    std::string getDescription() const override;
    void displayInfo() const override;
};

#endif
