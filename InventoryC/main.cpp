#include <iostream>
#include "Inventory.cpp"

void clearScreen(){
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void Display(){
    std::cout << "\n=== INVENTORY MANAGER ===\n"
              << "[1]  Add Product\n"
              << "[2]  Add Random Product\n"
              << "[3]  Display Products\n"
              << "[4]  Buy Product\n"
              << "[5]  Sell Product\n"
              << "[6]  Update Price\n"
              << "[7]  Update Stock\n"
              << "[8]  Remove Product\n"
              << "[9]  Sort by Price\n"
              << "[10] Show Wallet\n"
              << "[11] Show Transaction History\n"
              << "[12] Save & Exit\n"
              << "Choice: ";
}

int getInt(const std::string& prompt){
    int val;
    while(true){
        std::cout << prompt;
        std::cin >> val;
        if(std::cin.fail()){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid! Enter a number.\n";
        } else {
            std::cin.ignore();
            return val;
        }
    }
}

double getDouble(const std::string& prompt){
    double val;
    while(true){
        std::cout << prompt;
        std::cin >> val;
        if(std::cin.fail()){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid! Enter a number.\n";
        } else {
            std::cin.ignore();
            return val;
        }
    }
}

std::string getString(const std::string& prompt){
    std::string val;
    std::cout << prompt;
    std::getline(std::cin, val);
    return val;
}

int main(){
    Inventory inv;
    Wallet wallet(1000.0);

    // load previous session
    inv.loadFromFile("inventory.csv");
    wallet.loadHistory("transactions.csv");

    int choice;
    bool running = true;

    while(running){
        clearScreen();
        Display();

        choice = getInt("");

        clearScreen();

        if(choice == 1){
            int id          = getInt("ID: ");
            std::string name = getString("Name: ");
            double price    = getDouble("Price: $");
            inv.addProduct(createProduct(id, name, price));
            std::cout << "Product added!\n";

        } else if(choice == 2){
            int id = getInt("ID: ");
            inv.addProduct(createRandomProduct(id));
            std::cout << "Random product added!\n";

        } else if(choice == 3){
            inv.displayProducts();

        } else if(choice == 4){
            int id  = getInt("Product ID: ");
            int qty = getInt("Quantity: ");
            inv.buyProduct(id, qty, wallet);

        } else if(choice == 5){
            int id  = getInt("Product ID: ");
            int qty = getInt("Quantity: ");
            inv.sellProduct(id, qty, wallet);

        } else if(choice == 6){
            int id       = getInt("Product ID: ");
            double price = getDouble("New Price: $");
            inv.updatePrice(id, price);

        } else if(choice == 7){
            int id  = getInt("Product ID: ");
            int qty = getInt("Add Quantity: ");
            inv.UpdateStock(id, qty);

        } else if(choice == 8){
            int id = getInt("Product ID: ");
            inv.removeProduct(id);
            std::cout << "Product removed!\n";

        } else if(choice == 9){
            int sort = getInt("[1] Ascending  [2] Descending: ");
            inv.sortByPrice(sort == 1);
            std::cout << "Products sorted!\n";

        } else if(choice == 10){
            std::cout << "==== WALLET ====\n"
                      << "Balance:      $" << wallet.getBalance()     << "\n"
                      << "Total Spent:  $" << wallet.getTotalSpend()  << "\n"
                      << "Total Earned: $" << wallet.getTotalEarned() << "\n"
                      << "================\n";

        } else if(choice == 11){
            wallet.showHistory();

        } else if(choice == 12){
            inv.saveToFile("inventory.csv");
            wallet.saveHistory("transactions.csv");
            std::cout << "Everything saved! Goodbye!\n";
            running = false;

        } else {
            std::cout << "Invalid choice, try again!\n";
        }

        if(running){
            std::cout << "\n--------------------------\n";
            std::cout << "Press Enter to go back...";
            std::cin.get();
        }
    }

    return 0;
}