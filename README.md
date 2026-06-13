# 🛒 Online Shopping Cart System

A console-based **Online Shopping Cart System** developed in **C++** using Object-Oriented Programming (OOP) principles. This project simulates a simplified e-commerce platform where customers can browse products, manage shopping carts, apply discount coupons, place orders, and generate invoices.

The project demonstrates advanced OOP concepts including **Inheritance, Polymorphism, Encapsulation, Operator Overloading, Exception Handling, and File Handling**.

---

# 🚀 Features

## 📦 Product Catalog

* Browse available products
* Filter products by category
* Sort products by price
* Compare products using overloaded operators

## 🛍️ Shopping Cart

* Add products to cart
* Remove products from cart
* Update product quantities
* Automatic stock validation
* View cart contents and total cost

## 🎟️ Discount System

* Apply percentage-based discounts
* Apply flat amount discounts
* Validate coupon codes
* Handle invalid coupons gracefully

## 📄 Order Processing

* Generate unique order IDs
* Create detailed invoices
* Calculate taxes and final totals
* Save completed orders

## 💾 File Handling

* Store completed orders in **orders.txt**
* Maintain purchase history
* Load order records

## ⚠️ Custom Exception Handling

* OutOfStockException
* InvalidCouponException

---

# 🎯 OOP Concepts Implemented

## 1. Encapsulation

Sensitive product data such as price and stock are stored as private members.

```cpp
private:
    double price;
    int stock;
```

Access is controlled through public getter and setter functions.

---

## 2. Inheritance

Base Product Class:

```cpp
class Product
```

Derived Classes:

```cpp
class Electronics : public Product
class Clothing : public Product
class Groceries : public Product
```

All product categories share common attributes while maintaining category-specific behavior.

---

## 3. Polymorphism

Each product type overrides:

```cpp
virtual string getDescription()
```

### Electronics

Displays:

* Brand
* Warranty Information

### Clothing

Displays:

* Size
* Material

### Groceries

Displays:

* Expiry Date

---

## 4. Operator Overloading

Products can be sorted and compared using overloaded operators.

```cpp
bool operator<(const Product& other);
bool operator==(const Product& other);
```

This allows:

```cpp
sort(products.begin(), products.end());
```

---

## 5. Exception Handling

Custom exceptions are used to handle business logic errors.

```cpp
class OutOfStockException
class InvalidCouponException
```

Examples:

* Adding unavailable stock
* Using invalid coupon codes

---

# 📂 Project Structure

```text
OnlineShoppingCart/
│
├── Product.h
├── Product.cpp
│
├── Electronics.h
├── Electronics.cpp
│
├── Clothing.h
├── Clothing.cpp
│
├── Groceries.h
├── Groceries.cpp
│
├── Cart.h
├── Cart.cpp
│
├── Discount.h
├── Discount.cpp
│
├── Order.h
├── Order.cpp
│
├── Customer.h
├── Customer.cpp
│
├── Exceptions.h
│
├── orders.txt
│
├── main.cpp
│
└── README.md
```

---

# 🧩 Class Design

## Product

### Attributes

* productID
* name
* price
* stock
* category

### Methods

* displayInfo()
* getDescription()
* operator<()
* operator==()

---

## Electronics

### Additional Attributes

* brand
* warrantyYears

### Methods

* getDescription()

---

## Clothing

### Additional Attributes

* size
* material

### Methods

* getDescription()

---

## Groceries

### Additional Attributes

* expiryDate

### Methods

* getDescription()

---

## Cart

### Attributes

* items

### Methods

* addItem()
* removeItem()
* updateQuantity()
* displayCart()
* getTotal()
* clearCart()

---

## Discount

### Attributes

* code
* type
* value

### Methods

* apply()
* isValid()

---

## Order

### Attributes

* orderID
* customer
* cart
* discount
* timestamp

### Methods

* checkout()
* generateInvoice()
* saveToFile()

---

## Customer

### Attributes

* customerID
* name
* email
* orderHistory

### Methods

* placeOrder()
* viewOrders()

---

# 🛠️ Installation

## Clone Repository

```bash
git clone https://github.com/your-username/OnlineShoppingCart.git
```

## Navigate to Project Directory

```bash
cd OnlineShoppingCart
```

## Compile Project

```bash
g++ *.cpp -o shopping
```

## Run Application

```bash
./shopping
```

---

# 📋 Sample Menu

```text
===== ONLINE SHOPPING CART =====

1. View Products
2. Filter By Category
3. Sort Products By Price
4. Add Item To Cart
5. Remove Item From Cart
6. Update Quantity
7. View Cart
8. Apply Coupon
9. Checkout
10. View Orders
0. Exit

Enter Choice:
```

---

# 📄 Sample Invoice

```text
==================================
          ORDER INVOICE
==================================

Customer: Ahmad Khan

Laptop x1      Rs. 150000
Mouse x2       Rs. 3000

Subtotal:      Rs. 153000
Discount:      Rs. 10000
Tax (10%):     Rs. 14300

Total:         Rs. 157300

==================================
```

---

# 📚 Learning Outcomes

Through this project, I gained practical experience in:

* Object-Oriented Programming (OOP)
* Inheritance
* Polymorphism
* Encapsulation
* Operator Overloading
* Custom Exception Handling
* File Handling
* Data Management
* E-Commerce System Design

---

# 🔮 Future Improvements

* User Authentication System
* Product Reviews & Ratings
* Database Integration (MySQL)
* Online Payment Gateway
* Inventory Management Dashboard
* GUI using Qt
* Admin Panel
* Order Tracking System

---

# 👨‍💻 Author

**Ahmad Khan**

* Data Science Student
* Blockchain Developer
* Team Lead at FortisArena
* Basketball Player
* OOP Enthusiast

---

# ⭐ Support

If you found this project useful, please consider giving it a ⭐ on GitHub.

Happy Coding! 🚀
