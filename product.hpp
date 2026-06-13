#ifndef PRODUCT_HPP
#define PRODUCT_HPP

#include <string>
#include <iostream>

class Product {
protected:
    int product_id_;
    std::string name_;
    double price_;
    int stock_;
    std::string category_;

public:
    Product(int product_id, const std::string& name, double price, int stock,
            const std::string& category);
    virtual ~Product() = default;

    int getProductId() const;
    const std::string& getName() const;
    double getPrice() const;
    int getStock() const;
    const std::string& getCategory() const;

    void setStock(int stock);
    void reduceStock(int quantity);

    virtual std::string getDescription() const = 0;
    virtual void displayInfo() const;

    bool operator<(const Product& other) const;
    bool operator==(const Product& other) const;
    bool operator!=(const Product& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Product& product);
};

#endif
