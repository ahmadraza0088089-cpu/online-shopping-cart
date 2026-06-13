#ifndef CART_HPP
#define CART_HPP

#include "product.hpp"
#include <map>
#include <utility>
#include <string>

class Cart {
private:
    std::map<int, std::pair<Product*, int>> items_;

public:
    Cart() = default;

    void addItem(Product* product, int quantity);
    void removeItem(Product* product);
    void updateQuantity(Product* product, int quantity);
    double getTotal() const;
    void displayCart() const;
    void clear();

    bool isEmpty() const;
    int getItemCount() const;
    const std::map<int, std::pair<Product*, int>>& getItems() const;

    void deductStockFromProducts();
};

#endif
