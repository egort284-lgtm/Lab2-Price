
#include "Price.h"
#include <stdexcept>

Price::Price() {
    productName = "Unknown";
    storeName = "Unknown";
    cost = 0;

    std::cout << "Price: default constructor\n";
}

Price::Price(const std::string& product,
             const std::string& store,
             double price) {
    productName = product;
    storeName = store;
    setCost(price);

    std::cout << "Price: parameterized constructor\n";
}

Price::Price(const Price& other) {
    productName = other.productName;
    storeName = other.storeName;
    cost = other.cost;

    std::cout << "Price: copy constructor\n";
}

Price::~Price() {
    std::cout << "Price: destructor\n";
}

void Price::setProductName(const std::string& product) {
    if (product.empty()) {
        throw std::invalid_argument("Product name cannot be empty");
    }
    productName = product;
}

void Price::setStoreName(const std::string& store) {
    if (store.empty()) {
        throw std::invalid_argument("Store name cannot be empty");
    }
    storeName = store;
}

void Price::setCost(double price) {
    if (price < 0) {
        throw std::invalid_argument("Price cannot be negative");
    }
    cost = price;
}

std::string Price::getProductName() const {
    return productName;
}

std::string Price::getStoreName() const {
    return storeName;
}

double Price::getCost() const {
    return cost;
}

std::ostream& operator<<(std::ostream& out, const Price& price) {
    out << "Product: " << price.productName
        << ", Store: " << price.storeName
        << ", Price: " << price.cost << " rub.";
    return out;
}

std::istream& operator>>(std::istream& in, Price& price) {
    std::cout << "Enter product name: ";
    std::getline(in >> std::ws, price.productName);

    std::cout << "Enter store name: ";
    std::getline(in >> std::ws, price.storeName);

    std::cout << "Enter price: ";
    in >> price.cost;

    if (in && price.cost < 0) {
        throw std::invalid_argument("Price cannot be negative");
    }

    return in;
}
