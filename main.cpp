#include <iostream>
#include <limits>
#include "PriceList.h"
#include "TextProcessor.h"

int main() {
    PriceList list;
    int choice;

    do {
        std::cout << "\n===== PRICE MENU =====\n";
        std::cout << "1. Add product\n";
        std::cout << "2. Remove product\n";
        std::cout << "3. Edit product\n";
        std::cout << "4. Show all products\n";
        std::cout << "5. Find product\n";
        std::cout << "6. Process text file\n";
        std::cout << "0. Exit\n";
        std::cout << "Your choice: ";

        std::cin >> choice;

        try {
            if (choice == 1) {
                Price price;
                std::cin >> price;

                int position;
                std::cout << "Enter position (1-" << list.getSize() + 1 << "): ";
                std::cin >> position;

                list.add(price, position - 1);
                list.sort();
            }
            else if (choice == 2) {
                int position;
                list.showAll();

                std::cout << "Enter position: ";
                std::cin >> position;

                list.remove(position - 1);
            }
            else if (choice == 3) {
                int position;
                list.showAll();

                std::cout << "Enter position: ";
                std::cin >> position;

                list.edit(position - 1);
                list.sort();
            }
            else if (choice == 4) {
                list.showAll();
            }
            else if (choice == 5) {
                std::string name;

                std::cout << "Enter product name: ";
                std::getline(std::cin >> std::ws, name);

                list.findByName(name);
            }
            else if (choice == 6) {
                std::string fileName;

                std::cout << "Enter file name: ";
                std::cin >> fileName;

                TextProcessor::processFile(fileName);
            }
            else if (choice == 0) {
                std::cout << "Program finished.\n";
            }
            else {
                std::cout << "Invalid menu choice.\n";
            }
        }
        catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << "\n";
        }

    } while (choice != 0);

    return 0;
}