#ifndef DISCOUNT_HPP
#define DISCOUNT_HPP

#include <string>

class Discount {
private:
    std::string code_;
    std::string type_;
    double value_;
    bool active_;

public:
    Discount(const std::string& code, const std::string& type, double value,
             bool active = true);

    const std::string& getCode() const;
    const std::string& getType() const;
    double getValue() const;
    bool isValid() const;

    double apply(double total) const;
    void displayInfo() const;
};

#endif
