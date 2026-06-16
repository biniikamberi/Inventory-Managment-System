#include <iostream>
#include <vector>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <sstream>
#include <chrono>
#include <string>
#include <fstream>

#include "RANDOM.h"
#include "Product.h"
#include "clamp.h" 
#include "wallet_inv.h"
#include "Transcations.h"

using std::cout;
using std::vector;
using std::cin;
using namespace std::chrono;

class Inventory{
private:
    vector<Product> products;
public:
    void addProduct(const Product& product){
        products.push_back(product);
    }
    void displayProducts() const{
        cout<<"== Inventory Products =="<<'\n';
        for(const auto& product : products){
            cout<<"ID: "<<product.getId()<<"\nName: "<<product.getIdName()<<
            "\nPrice: $"<<
            product.getPrice()<<
            "\n======================="<<'\n';
        }
    }
    void removeProduct(int id){
        products.erase(std::remove_if(products.begin(), products.end(), [id](const Product& p){
            return p.getId() == id;
        }), products.end());
    }
    Product* findProduct(int id){
        for(auto& product: products){
            if(product.getId() == id){
                return &product;
            }
        }
        cout<<"ID NOT FOUND!";
        return nullptr; //Not found
    }
    void updatePrice(int id, double new_pr){
        for(auto& product: products){
            if(product.getId() == id){
                double oldPrice = product.getPrice();
                product.setPrice(new_pr);
                cout<<"Succesfully changed the "<<product.getId()<<" From "
                <<oldPrice<<" $ to "
                <<new_pr<<std::endl;

                return;
            }
        }
        cout<<"PRODUCT NOT FOUND!\n";
    }
    void UpdateStock(int id,unsigned int  new_quant){
        for(auto& product: products){
            if(product.getId() == id){
               product.addQuantity(new_quant);
               cout<<"Succesfully added "<<new_quant
               <<" new"<<product.getIdName()<<"\n";
               return;
            }
        }
        cout<<"ERROR COULDNT FIND THE ID!";
    }
    void sellProduct(int id,int quantity, Wallet& wallet){
        Transcation t;
        for(auto& product: products){
            if(product.getId() == id){
                if(product.getQuantity() < quantity){
                    cout<<"NOT ENOUGH STOCK!";
                    return;
                }


                double TotalPriceSold = product.getPrice() * quantity;                
                product.subtQuantity(quantity);
                wallet.addToBalance(TotalPriceSold);
                t.type = Transcation_Type::SELL;
                t.id_product_name = product.getIdName();
                t.quantity = quantity;
                t.amount = TotalPriceSold;

                wallet.addTranscationHistory(t);
                cout<<"SOLD "<<quantity
                <<" x "<<product.getIdName()
                <<" for "<<TotalPriceSold<<" $\n";

                return;
            }   
        }
        cout<<"ID NOT FOUND!";
    }

    void buyProduct(int id, int quantity, Wallet& wallet){
        Transcation t;
        for(auto& product: products){
            if(product.getId() == id){
                double totalCost = product.getPrice() * quantity;

                if(!wallet.spentBalance(totalCost)){
                    cout<<"|PAYMENT of "<<totalCost<<" DECLINED!!"
                    <<"\n YOU'RE BALANCE: "<<wallet.getBalance();
                    return;
                }
                product.addQuantity(quantity);

                t.type = Transcation_Type::BUY;
                t.id_product_name = product.getIdName();
                t.quantity = quantity;
                t.amount = totalCost;
                wallet.addTranscationHistory(t);

                cout<<"BOUGHT"<<quantity
                <<" x "<<product.getIdName()
                <<" for "<<totalCost<<" $\n";
                return;
            }
        }
        cout<<"ID NOT FOUND!";
    }
    void saveToFile(const std::string& filename) const{
        std::ofstream file(filename);
        if(!file.is_open()){
            cout<<"ERROR FILE COULD NOT BE LOADED!\n";
            return;
        }
        file<<"Id|Name|Price|Quantity\n";
        for(const auto& product: products){
            file<<product.getId()<<"|"
            <<product.getIdName()<<"|"
            <<product.getPrice()<<"|"
            <<product.getQuantity()<<"\n";
        }
        std::cout<<"Inventory Succesfully Saved "<<filename<<"\n";
    }
    void loadFromFile(const std::string& filename){
        std::ifstream file(filename);
        if(!file.is_open()){
            cout<<"ERROR FILE COULD NOT BE LOADED!\n";
            return;
        }

        products.clear();
        std::string line;
        std::getline(file, line); //to skip the header string name file
        while(std::getline(file,line)){
            std::stringstream ss(line);
            std::string tokens;

            int id;
            std::string name;
            double price;
            unsigned int quantity;
            std::getline(ss, tokens, '|'); id = std::stoi(tokens);
            std::getline(ss,name,'|');
            std::getline(ss,tokens,'|'); price = std::stod(tokens);
            std::getline(ss, tokens, '|'); quantity = std::stoul(tokens);
        Product p(id, name, price);
        p.addQuantity(quantity);
        products.push_back(p);
            
        }
        cout<<"Inventory loaded from "<<filename<<"\n";
    }


    void CLEARALL(){
        products.clear();
    }
    void sortByPrice(bool ascending = true){
        if(ascending){
            std::sort(products.begin(), products.end(), [](const Product& a, const Product& b){
                return a.getPrice() < b.getPrice();
            });
        }
        else{
            std::sort(products.begin(), products.end(), [](const Product& a, const Product& b){
                return a.getPrice() > b.getPrice();
            });
        }
    }
};

Product createProduct(int id, std::string id_name , double price){
return Product(id, id_name, price);
}
Product createRandomProduct(int id){
Random rand;
std::string id_name = "Product" + std::to_string(id);
double price = rand.randDouble(1.0,5000.0);
price = clamp(price, 1.0 , 5000.0);
return Product(id, id_name, price);
}
