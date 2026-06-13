#ifndef GROCERIES_HPP
#define GROCERIES_HPP

#include "product.hpp"
#include <string>

class Groceries : public Product {
private:
    std::string expiry_date_;

public:
    Groceries(int product_id, const std::string& name, double price, int stock,
              const std::string& expiry_date);

    const std::string& getExpiryDate() const;

    std::string getDescription() const override;
    void displayInfo() const override;
};

#endif
