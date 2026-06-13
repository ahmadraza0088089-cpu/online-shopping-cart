#ifndef ELECTRONICS_HPP
#define ELECTRONICS_HPP

#include "product.hpp"
#include <string>

class Electronics : public Product {
private:
    int warranty_years_;
    std::string brand_;

public:
    Electronics(int product_id, const std::string& name, double price, int stock,
                int warranty_years, const std::string& brand);

    int getWarrantyYears() const;
    const std::string& getBrand() const;

    std::string getDescription() const override;
    void displayInfo() const override;
};

#endif
