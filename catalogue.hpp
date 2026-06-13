#ifndef CATALOGUE_HPP
#define CATALOGUE_HPP

#include "product.hpp"
#include "discount.hpp"
#include <vector>
#include <memory>
#include <string>

class Catalogue {
private:
    std::vector<std::unique_ptr<Product>> products_;
    std::vector<Discount> discounts_;

public:
    void addProduct(std::unique_ptr<Product> product);
    void addDiscount(const Discount& discount);

    Product* findProductById(int product_id) const;
    Discount* findDiscountByCode(const std::string& code);

    void displayAll() const;
    void displayByCategory(const std::string& category) const;
    void displaySortedByPrice() const;

    const std::vector<std::unique_ptr<Product>>& getProducts() const;
    const std::vector<Discount>& getDiscounts() const;

    static Catalogue createSampleCatalogue();
};

#endif
