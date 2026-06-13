#include "catalogue.hpp"
#include "electronics.hpp"
#include "clothing.hpp"
#include "groceries.hpp"
#include <algorithm>
#include <iostream>
#include <iomanip>

void Catalogue::addProduct(std::unique_ptr<Product> product) {
    products_.push_back(std::move(product));
}

void Catalogue::addDiscount(const Discount& discount) {
    discounts_.push_back(discount);
}

Product* Catalogue::findProductById(int product_id) const {
    for (const auto& product : products_) {
        if (product->getProductId() == product_id) {
            return product.get();
        }
    }
    return nullptr;
}

Discount* Catalogue::findDiscountByCode(const std::string& code) {
    for (auto& discount : discounts_) {
        if (discount.getCode() == code) {
            return &discount;
        }
    }
    return nullptr;
}

void Catalogue::displayAll() const {
    std::cout << "\n  === PRODUCT CATALOGUE ===\n";
    std::cout << std::left << std::setw(6) << "ID"
              << std::setw(25) << "Name"
              << std::setw(10) << "Price"
              << std::setw(8) << "Stock"
              << std::setw(14) << "Category"
              << "Details\n";
    std::cout << std::string(90, '-') << '\n';

    for (const auto& product : products_) {
        product->displayInfo();
    }
    std::cout << '\n';
}

void Catalogue::displayByCategory(const std::string& category) const {
    std::cout << "\n  === " << category << " PRODUCTS ===\n";
    std::cout << std::left << std::setw(6) << "ID"
              << std::setw(25) << "Name"
              << std::setw(10) << "Price"
              << std::setw(8) << "Stock"
              << "Details\n";
    std::cout << std::string(70, '-') << '\n';

    bool found = false;
    for (const auto& product : products_) {
        if (product->getCategory() == category) {
            product->displayInfo();
            found = true;
        }
    }

    if (!found) {
        std::cout << "  No products found in category: " << category << '\n';
    }
    std::cout << '\n';
}

void Catalogue::displaySortedByPrice() const {
    std::vector<Product*> sorted;
    for (const auto& product : products_) {
        sorted.push_back(product.get());
    }

    std::sort(sorted.begin(), sorted.end(),
              [](Product* a, Product* b) { return *a < *b; });

    std::cout << "\n  === CATALOGUE SORTED BY PRICE (Low to High) ===\n";
    std::cout << std::left << std::setw(6) << "ID"
              << std::setw(25) << "Name"
              << std::setw(10) << "Price"
              << std::setw(8) << "Stock"
              << std::setw(14) << "Category"
              << "Details\n";
    std::cout << std::string(90, '-') << '\n';

    for (Product* product : sorted) {
        product->displayInfo();
    }
    std::cout << '\n';
}

const std::vector<std::unique_ptr<Product>>& Catalogue::getProducts() const {
    return products_;
}

const std::vector<Discount>& Catalogue::getDiscounts() const {
    return discounts_;
}

Catalogue Catalogue::createSampleCatalogue() {
    Catalogue catalogue;

    catalogue.addProduct(std::make_unique<Electronics>(
        1, "Wireless Headphones", 79.99, 25, 2, "Sony"));
    catalogue.addProduct(std::make_unique<Electronics>(
        2, "Smart Watch", 199.99, 15, 1, "Samsung"));
    catalogue.addProduct(std::make_unique<Electronics>(
        3, "USB-C Laptop Charger", 34.99, 40, 1, "Anker"));

    catalogue.addProduct(std::make_unique<Clothing>(
        4, "Cotton T-Shirt", 24.99, 50, "M", "Cotton"));
    catalogue.addProduct(std::make_unique<Clothing>(
        5, "Denim Jeans", 59.99, 30, "32", "Denim"));
    catalogue.addProduct(std::make_unique<Clothing>(
        6, "Winter Jacket", 129.99, 12, "L", "Polyester"));

    catalogue.addProduct(std::make_unique<Groceries>(
        7, "Organic Milk (1L)", 3.49, 100, "2026-07-15"));
    catalogue.addProduct(std::make_unique<Groceries>(
        8, "Whole Wheat Bread", 2.99, 60, "2026-06-20"));
    catalogue.addProduct(std::make_unique<Groceries>(
        9, "Fresh Apples (1kg)", 4.99, 45, "2026-06-25"));
    catalogue.addProduct(std::make_unique<Groceries>(
        10, "Premium Coffee Beans", 12.99, 35, "2026-12-01"));

    catalogue.addDiscount(Discount("SAVE10", "percent", 10.0));
    catalogue.addDiscount(Discount("FLAT20", "flat", 20.0));
    catalogue.addDiscount(Discount("WELCOME5", "percent", 5.0));
    catalogue.addDiscount(Discount("EXPIRED50", "percent", 50.0, false));

    return catalogue;
}
