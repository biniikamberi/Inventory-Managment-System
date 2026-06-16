#ifndef RANDOM_H
#define RANDOM_H

#include <random>
#include <chrono>

class Random{
private:
    std::mt19937 engine;
public:
    Random(){
        unsigned seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
        engine.seed(seed);
    }

    //seed manual
    void seed(unsigned s){
        engine.seed(s);
    }
    //int [min,max]
    int randInt(int min, int max){
        std::uniform_int_distribution<int> dist(min, max);
        return dist(engine);
    }
    //float [min,max]
    float randFloat(float min, float max){
        std::uniform_real_distribution<float> dist(min,max);
        return dist(engine);
    }
    //double [min,max]
    double randDouble(double min, double max){
        std::uniform_real_distribution<double> dist(min,max);
        return dist(engine);
    }
    //bool [min,max]  basically in other meanings either 0->False or 1->True
    bool randBool(){
        std::bernoulli_distribution dist(0.5); // 50% chance for true or false
        return dist(engine);
    }

};

#endif