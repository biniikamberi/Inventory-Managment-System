#ifndef Transcations_H
#define Transcations_H

#include <string>

enum class Transcation_Type{
    BUY,
    SELL
};

struct Transcation{
    Transcation_Type type;
    std::string id_product_name;
    unsigned int quantity;
    double amount;
};

#endif
