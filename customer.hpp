#ifndef CUSTOMER_HPP
#define CUSTOMER_HPP

#include "cart.hpp"
#include "order.hpp"
#include <string>
#include <vector>
#include <memory>

class Customer {
private:
    int customer_id_;
    std::string name_;
    std::string email_;
    std::vector<std::unique_ptr<Order>> order_history_;

public:
    Customer(int customer_id, const std::string& name, const std::string& email);

    int getCustomerId() const;
    const std::string& getName() const;
    const std::string& getEmail() const;
    const std::vector<std::unique_ptr<Order>>& getOrderHistory() const;

    Order* placeOrder(Cart& cart, const std::string& discount_code,
                      const std::vector<Discount>& available_discounts);
    void viewOrders() const;
    void displayInfo() const;
};

#endif
