#ifndef wallet_inv_H
#define wallet_inv_H

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>

#include "Transcations.h"

class Wallet{
private:
    double balance;
    double totalSpent;
    double totalEarn;
    std::vector<Transcation> history;

public:
    Wallet(double initialBalance = 0): balance(initialBalance), totalSpent(0), totalEarn(0) {};
    double getBalance() const{return balance;}
    double getTotalSpend() const{return totalSpent;}
    double getTotalEarned() const{return totalEarn;}

    void addToBalance(double mny){
        balance += mny;
        totalEarn += mny;
    }
    bool spentBalance(double spent_mny){
        if(spent_mny > balance){
            std::cout<<"DECLINED PURCHASE!";
            return false;
        }
        else
        balance -= spent_mny;
        totalSpent += spent_mny;
        return true;
    }

    void addTranscationHistory(const Transcation& transcati){
        history.push_back(transcati);
    }
    void showHistory() const{
        if(history.empty()){
            std::cout<<"NOT FOUND!!";
            return;
        }   
        for(const auto& Transcation: history){
            if(Transcation.type == Transcation_Type::BUY){
                std::cout<<"BUY";
         }else{std::cout<<"SELL";}
                std::cout<<"|"
                <<Transcation.id_product_name
                <<"|Amount: "
                <<Transcation.amount<<" $\n";
        }
    }



    void saveHistory(const std::string& filename){
        std::ofstream file(filename);
        if(!file.is_open()){
            std::cout<<"ERROR FILE COULD NOT BE LOADED!!!";
            return;
        }
        file<<"Type,Name,Quantity,Amount\n";
        for(const auto& t: history){
            file << (t.type == Transcation_Type::BUY ? "BUY" : "SELL") << ","
             << t.id_product_name<< ","
             << t.quantity<< ","
             << t.amount<< "\n";
        }
        std::cout<<"TRANSCATIONS HISTORY SAVE TO "<<filename<<"\n";
    }

    void loadHistory(const std::string& filename){
        std::ifstream file(filename);
        if(!file.is_open()){
            std::cout<<"ERROR FILE COULD NOT BE LOADED!!!";
            return;
        }
        history.clear();

        std::string line;
        std::getline(file,line);

        while(std::getline(file,line)){
        std::stringstream ss(line);

        std::string token;
        Transcation t;

        std::getline(ss, token, ',');
        t.type = (token == "BUY") ? Transcation_Type::BUY : Transcation_Type::SELL;

        std::getline(ss, t.id_product_name, ',');

        std::getline(ss, token, ','); t.quantity = std::stoul(token);
        std::getline(ss, token, ','); t.amount   = std::stod(token);

        history.push_back(t);
        }
        std::cout<<"TRANSCATION HISTORY LOADED FROM "<<filename;
    }
};


#endif