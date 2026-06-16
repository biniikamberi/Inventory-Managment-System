#ifndef PRODUCT_H
#define PRODUCT_H

#include <string.h>
#include <string>

class Product{
private:
    int id;
    std::string id_name;
    unsigned int quantity;
    double price;
public:
    Product(int id, std::string id_name, double price) : id(id), id_name(id_name), price(price), quantity(0) {}
    int getId() const { return id; }
    std::string getIdName() const { return id_name; }
    unsigned int getQuantity() const{ return quantity;}
    double getPrice() const { return price; }    

    void setPrice(double newPrice){
        price = newPrice;
    }
    void addQuantity(int addQuantity){
        quantity += addQuantity;
    }
    void subtQuantity(int subtract){
        if(subtract <= quantity) quantity -= subtract;
    }
};
#endif // PRODUCT_H