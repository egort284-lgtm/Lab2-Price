
#ifndef PRICELIST_H
#define PRICELIST_H

#include "Price.h"

class PriceList {
private:
    Price** items;
    int size;
    int capacity;

    void grow();

public:
    PriceList();
    PriceList(int initialCapacity);
    PriceList(const PriceList& other);
    ~PriceList();

    void add(const Price& price, int position);
    void remove(int position);
    void edit(int position);

    void sort();
    void showAll() const;
    void findByName(const std::string& name) const;

    int getSize() const;
};

#endif
