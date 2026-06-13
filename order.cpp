#include "order.hpp"
#include "customer.hpp"
#include "exceptions.hpp"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>

int Order::next_order_id_ = 1001;

Order::Order(Cart cart, Customer* customer, const Discount& discount)
    : order_id_(next_order_id_++),
      cart_(std::move(cart)),
      customer_(customer),
      discount_(discount),
      subtotal_(0.0),
      discount_amount_(0.0),
      tax_amount_(0.0),
      total_(0.0),
      completed_(false) {
    timestamp_ = getCurrentTimestamp();
}

int Order::getOrderId() const { return order_id_; }

double Order::getSubtotal() const { return subtotal_; }

double Order::getDiscountAmount() const { return discount_amount_; }

double Order::getTaxAmount() const { return tax_amount_; }

double Order::getTotal() const { return total_; }

const std::string& Order::getTimestamp() const { return timestamp_; }

bool Order::isCompleted() const { return completed_; }

std::string Order::getCurrentTimestamp() const {
    std::time_t now = std::time(nullptr);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return std::string(buffer);
}

void Order::checkout() {
    if (cart_.isEmpty()) {
        throw std::runtime_error("Cannot checkout with an empty cart.");
    }
    if (customer_ == nullptr) {
        throw std::runtime_error("Cannot checkout without a customer.");
    }

    for (const auto& entry : cart_.getItems()) {
        Product* product = entry.second.first;
        int quantity = entry.second.second;
        if (quantity > product->getStock()) {
            std::ostringstream oss;
            oss << "Only " << product->getStock() << " unit(s) of " << product->getName()
                << " available at checkout.";
            throw OutOfStockError(oss.str());
        }
    }

    subtotal_ = cart_.getTotal();

    if (discount_.isValid() && !discount_.getCode().empty()) {
        discount_amount_ = discount_.apply(subtotal_);
    } else {
        discount_amount_ = 0.0;
    }

    double after_discount = subtotal_ - discount_amount_;
    tax_amount_ = after_discount * TAX_RATE;
    total_ = after_discount + tax_amount_;

    cart_.deductStockFromProducts();
    completed_ = true;
}

std::string Order::generateInvoice() const {
    std::ostringstream invoice;

    invoice << "============================================================\n";
    invoice << "                    ORDER INVOICE\n";
    invoice << "============================================================\n";
    invoice << "Order ID   : " << order_id_ << '\n';
    invoice << "Date/Time  : " << timestamp_ << '\n';

    if (customer_ != nullptr) {
        invoice << "Customer   : " << customer_->getName()
                << " (" << customer_->getEmail() << ")\n";
        invoice << "Customer ID: " << customer_->getCustomerId() << '\n';
    }

    invoice << "------------------------------------------------------------\n";
    invoice << std::left << std::setw(6) << "ID"
            << std::setw(24) << "Product"
            << std::setw(6) << "Qty"
            << std::setw(10) << "Price"
            << std::setw(12) << "Subtotal" << '\n';
    invoice << "------------------------------------------------------------\n";

    for (const auto& entry : cart_.getItems()) {
        Product* product = entry.second.first;
        int quantity = entry.second.second;
        double line_total = product->getPrice() * quantity;

        invoice << std::left << std::setw(6) << product->getProductId()
                << std::setw(24) << product->getName()
                << std::setw(6) << quantity
                << std::fixed << std::setprecision(2)
                << std::setw(10) << product->getPrice()
                << std::setw(12) << line_total << '\n';
        invoice << "        " << product->getDescription() << '\n';
    }

    invoice << "------------------------------------------------------------\n";
    invoice << std::right << std::setw(52) << "Subtotal:"
            << std::setw(10) << std::fixed << std::setprecision(2) << subtotal_ << '\n';

    if (!discount_.getCode().empty() && discount_amount_ > 0) {
        invoice << std::setw(52) << ("Discount (" + discount_.getCode() + "):")
                << std::setw(10) << -discount_amount_ << '\n';
    }

    invoice << std::setw(52) << ("Tax (" + std::to_string(static_cast<int>(TAX_RATE * 100)) + "%):")
            << std::setw(10) << tax_amount_ << '\n';
    invoice << std::setw(52) << "TOTAL:"
            << std::setw(10) << total_ << '\n';
    invoice << "============================================================\n";

    return invoice.str();
}

void Order::saveToFile(const std::string& filename) const {
    if (!completed_) {
        throw std::runtime_error("Cannot save an order that has not been checked out.");
    }

    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) {
        throw std::runtime_error("Unable to open file for writing: " + filename);
    }

    file << generateInvoice() << '\n';
    file.close();
}

void Order::displaySummary() const {
    std::cout << generateInvoice();
}
