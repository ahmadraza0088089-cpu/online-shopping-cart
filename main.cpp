#include "catalogue.hpp"
#include "cart.hpp"
#include "customer.hpp"
#include "exceptions.hpp"
#include <iostream>
#include <limits>
#include <string>

namespace {

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt) {
    int value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cout << "  Invalid input. Please enter a number: ";
        clearInput();
    }
    clearInput();
    return value;
}

std::string readLine(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

void printHeader() {
    std::cout << "\n";
    std::cout << "  ============================================================\n";
    std::cout << "           ONLINE SHOPPING CART - E-Commerce Platform\n";
    std::cout << "  ============================================================\n";
}

void printMainMenu() {
    std::cout << "\n  --- MAIN MENU ---\n";
    std::cout << "  1.  Browse all products\n";
    std::cout << "  2.  Browse by category (Electronics / Clothing / Groceries)\n";
    std::cout << "  3.  Browse sorted by price\n";
    std::cout << "  4.  View product details\n";
    std::cout << "  5.  Add item to cart\n";
    std::cout << "  6.  View cart\n";
    std::cout << "  7.  Update cart item quantity\n";
    std::cout << "  8.  Remove item from cart\n";
    std::cout << "  9.  View available discount codes\n";
    std::cout << "  10. Checkout (place order)\n";
    std::cout << "  11. View order history\n";
    std::cout << "  12. View customer profile\n";
    std::cout << "  13. Clear cart\n";
    std::cout << "  0.  Exit\n";
    std::cout << "  -----------------\n";
}

void browseByCategory(Catalogue& catalogue) {
    std::cout << "\n  Categories:\n";
    std::cout << "  1. Electronics\n";
    std::cout << "  2. Clothing\n";
    std::cout << "  3. Groceries\n";

    int choice = readInt("  Select category (1-3): ");
    switch (choice) {
        case 1:
            catalogue.displayByCategory("Electronics");
            break;
        case 2:
            catalogue.displayByCategory("Clothing");
            break;
        case 3:
            catalogue.displayByCategory("Groceries");
            break;
        default:
            std::cout << "  Invalid category selection.\n";
    }
}

void viewProductDetails(Catalogue& catalogue) {
    int product_id = readInt("  Enter product ID: ");
    Product* product = catalogue.findProductById(product_id);
    if (product == nullptr) {
        std::cout << "  Product not found.\n";
        return;
    }

    std::cout << "\n  --- Product Details ---\n";
    std::cout << "  ID       : " << product->getProductId() << '\n';
    std::cout << "  Name     : " << product->getName() << '\n';
    std::cout << "  Price    : $" << product->getPrice() << '\n';
    std::cout << "  Stock    : " << product->getStock() << '\n';
    std::cout << "  Category : " << product->getCategory() << '\n';
    std::cout << "  Details  : " << product->getDescription() << '\n';
}

void addToCart(Catalogue& catalogue, Cart& cart) {
    int product_id = readInt("  Enter product ID to add: ");
    Product* product = catalogue.findProductById(product_id);
    if (product == nullptr) {
        std::cout << "  Product not found.\n";
        return;
    }

    int quantity = readInt("  Enter quantity: ");
    try {
        cart.addItem(product, quantity);
        std::cout << "  Added " << quantity << " x " << product->getName() << " to cart.\n";
    } catch (const OutOfStockError& e) {
        std::cout << "  Error: " << e.what() << '\n';
    } catch (const std::exception& e) {
        std::cout << "  Error: " << e.what() << '\n';
    }
}

void updateCartItem(Cart& cart) {
    int product_id = readInt("  Enter product ID to update: ");
    bool found = false;
    for (const auto& entry : cart.getItems()) {
        if (entry.first == product_id) {
            found = true;
            break;
        }
    }
    if (!found) {
        std::cout << "  Product not in cart.\n";
        return;
    }

    Product* product = cart.getItems().at(product_id).first;
    int quantity = readInt("  Enter new quantity (0 to remove): ");
    try {
        cart.updateQuantity(product, quantity);
        if (quantity == 0) {
            std::cout << "  Item removed from cart.\n";
        } else {
            std::cout << "  Quantity updated.\n";
        }
    } catch (const OutOfStockError& e) {
        std::cout << "  Error: " << e.what() << '\n';
    }
}

void removeFromCart(Cart& cart) {
    int product_id = readInt("  Enter product ID to remove: ");
    auto it = cart.getItems().find(product_id);
    if (it == cart.getItems().end()) {
        std::cout << "  Product not in cart.\n";
        return;
    }
    cart.removeItem(it->second.first);
    std::cout << "  Item removed from cart.\n";
}

void viewDiscounts(const Catalogue& catalogue) {
    std::cout << "\n  === AVAILABLE DISCOUNT CODES ===\n";
    for (const auto& discount : catalogue.getDiscounts()) {
        discount.displayInfo();
    }
    std::cout << '\n';
}

void checkout(Customer& customer, Cart& cart, const Catalogue& catalogue) {
    if (cart.isEmpty()) {
        std::cout << "  Your cart is empty. Add items before checkout.\n";
        return;
    }

    cart.displayCart();

    std::string code = readLine("  Enter discount code (or press Enter to skip): ");
    try {
        Order* order = customer.placeOrder(cart, code, catalogue.getDiscounts());
        std::cout << "\n  Order placed successfully!\n";
        order->displaySummary();
        std::cout << "  Order saved to orders.txt\n";
    } catch (const InvalidCouponError& e) {
        std::cout << "  Coupon Error: " << e.what() << '\n';
    } catch (const OutOfStockError& e) {
        std::cout << "  Stock Error: " << e.what() << '\n';
    } catch (const std::exception& e) {
        std::cout << "  Error: " << e.what() << '\n';
    }
}

}  // namespace

int main() {
    Catalogue catalogue = Catalogue::createSampleCatalogue();
    Cart cart;
    Customer customer(101, "Ali Khan", "ali.khan@email.com");

    printHeader();
    customer.displayInfo();

    bool running = true;
    while (running) {
        printMainMenu();
        int choice = readInt("  Enter your choice: ");

        switch (choice) {
            case 1:
                catalogue.displayAll();
                break;
            case 2:
                browseByCategory(catalogue);
                break;
            case 3:
                catalogue.displaySortedByPrice();
                break;
            case 4:
                viewProductDetails(catalogue);
                break;
            case 5:
                addToCart(catalogue, cart);
                break;
            case 6:
                cart.displayCart();
                break;
            case 7:
                updateCartItem(cart);
                break;
            case 8:
                removeFromCart(cart);
                break;
            case 9:
                viewDiscounts(catalogue);
                break;
            case 10:
                checkout(customer, cart, catalogue);
                break;
            case 11:
                customer.viewOrders();
                break;
            case 12:
                customer.displayInfo();
                break;
            case 13:
                cart.clear();
                std::cout << "  Cart cleared.\n";
                break;
            case 0:
                running = false;
                std::cout << "\n  Thank you for shopping! Goodbye.\n\n";
                break;
            default:
                std::cout << "  Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
