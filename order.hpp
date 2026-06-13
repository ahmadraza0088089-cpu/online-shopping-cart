#ifndef ORDER_HPP
#define ORDER_HPP

#include "cart.hpp"
#include "discount.hpp"
#include <string>

class Customer;

class Order {
private:
    static int next_order_id_;

    int order_id_;
    Cart cart_;
    Customer* customer_;
    Discount discount_;
    std::string timestamp_;
    double subtotal_;
    double discount_amount_;
    double tax_amount_;
    double total_;
    bool completed_;

    static constexpr double TAX_RATE = 0.10;

    std::string getCurrentTimestamp() const;

public:
    Order(Cart cart, Customer* customer, const Discount& discount);

    int getOrderId() const;
    double getSubtotal() const;
    double getDiscountAmount() const;
    double getTaxAmount() const;
    double getTotal() const;
    const std::string& getTimestamp() const;
    bool isCompleted() const;

    void checkout();
    std::string generateInvoice() const;
    void saveToFile(const std::string& filename = "orders.txt") const;
    void displaySummary() const;
};

#endif
