#include "customer.hpp"
#include "exceptions.hpp"
#include <algorithm>
#include <iostream>
#include <iomanip>

Customer::Customer(int customer_id, const std::string& name, const std::string& email)
    : customer_id_(customer_id), name_(name), email_(email) {}

int Customer::getCustomerId() const { return customer_id_; }

const std::string& Customer::getName() const { return name_; }

const std::string& Customer::getEmail() const { return email_; }

const std::vector<std::unique_ptr<Order>>& Customer::getOrderHistory() const {
    return order_history_;
}

Order* Customer::placeOrder(Cart& cart, const std::string& discount_code,
                            const std::vector<Discount>& available_discounts) {
    if (cart.isEmpty()) {
        throw std::runtime_error("Cannot place an order with an empty cart.");
    }

    Discount applied_discount("", "flat", 0.0, false);

    if (!discount_code.empty()) {
        auto it = std::find_if(available_discounts.begin(), available_discounts.end(),
                               [&](const Discount& d) {
                                   return d.getCode() == discount_code;
                               });

        if (it == available_discounts.end()) {
            throw InvalidCouponError("Coupon code '" + discount_code + "' does not exist.");
        }
        if (!it->isValid()) {
            throw InvalidCouponError("Coupon code '" + discount_code + "' is not valid.");
        }
        applied_discount = *it;
    }

    auto order = std::make_unique<Order>(cart, this, applied_discount);
    order->checkout();
    order->saveToFile();

    Order* order_ptr = order.get();
    order_history_.push_back(std::move(order));
    cart.clear();

    return order_ptr;
}

void Customer::viewOrders() const {
    if (order_history_.empty()) {
        std::cout << "\n  No orders found for " << name_ << ".\n";
        return;
    }

    std::cout << "\n  Order History for " << name_ << " (" << email_ << ")\n";
    std::cout << "  ============================================================\n";

    for (const auto& order : order_history_) {
        std::cout << "  Order #" << order->getOrderId()
                  << " | Date: " << order->getTimestamp()
                  << " | Total: $" << std::fixed << std::setprecision(2)
                  << order->getTotal() << '\n';
    }
    std::cout << '\n';
}

void Customer::displayInfo() const {
    std::cout << "\n  Customer ID : " << customer_id_ << '\n';
    std::cout << "  Name        : " << name_ << '\n';
    std::cout << "  Email       : " << email_ << '\n';
    std::cout << "  Total Orders: " << order_history_.size() << '\n';
}
