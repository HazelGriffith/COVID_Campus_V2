#ifndef OUTDOORS_HPP
#define OUTDOORS_HPP

#include <random>
#include <iostream>
#include "cadmium/modeling/devs/atomic.hpp"

using namespace cadmium;

struct Outdoors_State {
    double sigma;
    //you can have as many state variables as you want/ need

    explicit Outdoors_State(): sigma(1){
    }
};

#ifndef NO_LOGGING
std::ostream& operator<<(std::ostream &out, const Outdoors_State& state) {
    out  << "{" << state.sigma << "}";
    return out;
}
#endif

class Outdoors : public Atomic<Outdoors_State> {
    public:

    //Declare your ports here

    Outdoors(const std::string id) : Atomic<Outdoors_State>(id, Outdoors_State()) {
        //Constructor of your atomic model. Initialize ports here.
    }

    // inernal transition
    void internalTransition(Outdoors_State& state) const override {
        //your internal transition function goes here
        state.sigma += 1;
    }

    // external transition
    void externalTransition(Outdoors_State& state, double e) const override {
        //your external transition function hoes here
    }
    
    
    // output function
    void output(const Outdoors_State& state) const override {
        //your output function goes here
    }

    // time_advance function
    [[nodiscard]] double timeAdvance(const Outdoors_State& state) const override {     
            return state.sigma;
    }
};

#endif