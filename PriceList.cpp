
#include "PriceList.h"
#include <iostream>
#include <stdexcept>
#include <string>

PriceList::PriceList() {
    capacity = 4;
    size = 0;
    items = new Price*[capacity];

    std::cout << "PriceList: default constructor\n";
}

PriceList::PriceList(int initialCapacity) {
    if (initialCapacity <= 0) {
        throw std::invalid_argument("Capacity must be positive");
    }

    capacity = initialCapacity;
    size = 0;
    items = new Price*[capacity];

    std::cout << "PriceList: parameterized constructor\n";
}

PriceList::PriceList(const PriceList& other) {
    capacity = other.capacity;
    size = 0;
    items = new Price*[capacity];

    try {
        for (int i = 0; i < other.size; i++) {
            items[i] = new Price(*other.items[i]);
            size++;
        }
    }
    catch (...) {
        for (int i = 0; i < size; i++) {
            delete items[i];
        }
        delete[] items;
        throw;
    }

    std::cout << "PriceList: copy constructor\n";
}

PriceList::~PriceList() {
    for (int i = 0; i < size; i++) {
        delete items[i];
    }

    delete[] items;

    std::cout << "PriceList: destructor\n";
}

void PriceList::grow() {
    capacity *= 2;

    Price** newItems = new Price*[capacity];

    for (int i = 0; i < size; i++) {
        newItems[i] = items[i];
    }

    delete[] items;
    items = newItems;
}

void PriceList::add(const Price& price, int position) {
    if (position < 0 || position > size) {
        throw std::out_of_range("Invalid position");
    }

    if (size == capacity) {
        grow();
    }

    for (int i = size; i > position; i--) {
        items[i] = items[i - 1];
    }

    items[position] = new Price(price);
    size++;
}

void PriceList::remove(int position) {
    if (position < 0 || position >= size) {
        throw std::out_of_range("Invalid position");
    }

    delete items[position];

    for (int i = position; i < size - 1; i++) {
        items[i] = items[i + 1];
    }

    size--;
}

void PriceList::edit(int position) {
    if (position < 0 || position >= size) {
        throw std::out_of_range("Invalid position");
    }

    std::cin >> *items[position];
}

void PriceList::sort() {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (items[j]->getProductName() >
                items[j + 1]->getProductName()) {
                Price* temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

void PriceList::showAll() const {
    if (size == 0) {
        std::cout << "The list is empty.\n";
        return;
    }

    for (int i = 0; i < size; i++) {
        std::cout << i + 1 << ". " << *items[i] << "\n";
    }
}

void PriceList::findByName(const std::string& name) const {
    bool found = false;

    for (int i = 0; i < size; i++) {
        if (items[i]->getProductName() == name) {
            std::cout << *items[i] << "\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "Product not found.\n";
    }
}

int PriceList::getSize() const {
    return size;
}

