#ifndef FILTER_PEOPLE_OUT_HPP
#define FILTER_PEOPLE_OUT_HPP

#include <random>
#include <iostream>
#include "cadmium/modeling/devs/atomic.hpp"

using namespace cadmium;

struct Filter_People_Out_State {
    double sigma;
    //you can have as many state variables as you want/ need

    explicit Filter_People_Out_State(): sigma(1){
    }
};

#ifndef NO_LOGGING
std::ostream& operator<<(std::ostream &out, const Filter_People_Out_State& state) {
    out  << "{" << state.sigma << "}";
    return out;
}
#endif

class Filter_People_Out_ : public Atomic<Filter_People_Out_State> {
    public:

    //Declare your ports here

    Filter_People_Out_(const std::string id) : Atomic<Filter_People_Out_State>(id, Filter_People_Out_State()) {
        //Constructor of your atomic model. Initialize ports here.
    }

    // inernal transition
    void internalTransition(Filter_People_Out_State& state) const override {
        //your internal transition function goes here
        state.sigma += 1;
    }

    // external transition
    void externalTransition(Filter_People_Out_State& state, double e) const override {
        //your external transition function hoes here
    }
    
    
    // output function
    void output(const Filter_People_Out_State& state) const override {
        //your output function goes here
    }

    // time_advance function
    [[nodiscard]] double timeAdvance(const Filter_People_Out_State& state) const override {     
            return state.sigma;
    }
};

#endif