#include "cart.hpp"
#include "exceptions.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>

void Cart::addItem(Product* product, int quantity) {
    if (product == nullptr) {
        throw std::invalid_argument("Cannot add a null product to the cart.");
    }
    if (quantity <= 0) {
        throw std::invalid_argument("Quantity must be greater than zero.");
    }

    int current_qty = 0;
    auto it = items_.find(product->getProductId());
    if (it != items_.end()) {
        current_qty = it->second.second;
    }

    int total_requested = current_qty + quantity;
    if (total_requested > product->getStock()) {
        std::ostringstream oss;
        oss << "Only " << product->getStock() << " unit(s) of " << product->getName()
            << " available.";
        throw OutOfStockError(oss.str());
    }

    items_[product->getProductId()] = {product, total_requested};
}

void Cart::removeItem(Product* product) {
    if (product == nullptr) {
        return;
    }
    items_.erase(product->getProductId());
}

void Cart::updateQuantity(Product* product, int quantity) {
    if (product == nullptr) {
        throw std::invalid_argument("Cannot update quantity for a null product.");
    }
    if (quantity <= 0) {
        removeItem(product);
        return;
    }
    if (quantity > product->getStock()) {
        std::ostringstream oss;
        oss << "Only " << product->getStock() << " unit(s) of " << product->getName()
            << " available.";
        throw OutOfStockError(oss.str());
    }
    items_[product->getProductId()] = {product, quantity};
}

double Cart::getTotal() const {
    double total = 0.0;
    for (const auto& entry : items_) {
        Product* product = entry.second.first;
        int quantity = entry.second.second;
        total += product->getPrice() * quantity;
    }
    return total;
}

void Cart::displayCart() const {
    if (items_.empty()) {
        std::cout << "\n  Your cart is empty.\n";
        return;
    }

    std::cout << "\n  +------+--------------------------+-------+----------+----------+\n";
    std::cout << "  |  ID  | Product                  |  Qty  |   Price  |  Subtotal|\n";
    std::cout << "  +------+--------------------------+-------+----------+----------+\n";

    for (const auto& entry : items_) {
        Product* product = entry.second.first;
        int quantity = entry.second.second;
        double subtotal = product->getPrice() * quantity;

        std::cout << "  | " << std::setw(4) << product->getProductId() << " | "
                  << std::setw(24) << product->getName() << " | "
                  << std::setw(5) << quantity << " | "
                  << std::fixed << std::setprecision(2) << std::setw(8) << product->getPrice()
                  << " | " << std::setw(8) << subtotal << " |\n";
    }

    std::cout << "  +------+--------------------------+-------+----------+----------+\n";
    std::cout << "  Cart Total: $" << std::fixed << std::setprecision(2) << getTotal() << "\n\n";
}

void Cart::clear() { items_.clear(); }

bool Cart::isEmpty() const { return items_.empty(); }

int Cart::getItemCount() const {
    int count = 0;
    for (const auto& entry : items_) {
        count += entry.second.second;
    }
    return count;
}

const std::map<int, std::pair<Product*, int>>& Cart::getItems() const {
    return items_;
}

void Cart::deductStockFromProducts() {
    for (const auto& entry : items_) {
        Product* product = entry.second.first;
        int quantity = entry.second.second;
        product->reduceStock(quantity);
    }
}
