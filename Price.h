
#ifndef PRICE_H
#define PRICE_H

#include <iostream>
#include <string>

class Price {
private:
    std::string productName;
    std::string storeName;
    double cost;

public:
    Price();
    Price(const std::string& product, const std::string& store, double price);
    Price(const Price& other);
    ~Price();

    void setProductName(const std::string& product);
    void setStoreName(const std::string& store);
    void setCost(double price);

    std::string getProductName() const;
    std::string getStoreName() const;
    double getCost() const;

    friend std::ostream& operator<<(std::ostream& out, const Price& price);
    friend std::istream& operator>>(std::istream& in, Price& price);
};

#endif
