#ifndef FILTER_PROB_EXP_HPP
#define FILTER_PROB_EXP_HPP

#include <random>
#include <iostream>
#include "cadmium/modeling/devs/atomic.hpp"

using namespace cadmium;

struct Filter_Prob_Exp_State {
    double sigma;
    //you can have as many state variables as you want/ need

    explicit Filter_Prob_Exp_State(): sigma(1){
    }
};

#ifndef NO_LOGGING
std::ostream& operator<<(std::ostream &out, const Filter_Prob_Exp_State& state) {
    out  << "{" << state.sigma << "}";
    return out;
}
#endif

class Filter_Prob_Exp_ : public Atomic<Filter_Prob_Exp_State> {
    public:

    //Declare your ports here

    Filter_Prob_Exp_(const std::string id) : Atomic<Filter_Prob_Exp_State>(id, Filter_Prob_Exp_State()) {
        //Constructor of your atomic model. Initialize ports here.
    }

    // inernal transition
    void internalTransition(Filter_Prob_Exp_State& state) const override {
        //your internal transition function goes here
        state.sigma += 1;
    }

    // external transition
    void externalTransition(Filter_Prob_Exp_State& state, double e) const override {
        //your external transition function hoes here
    }
    
    
    // output function
    void output(const Filter_Prob_Exp_State& state) const override {
        //your output function goes here
    }

    // time_advance function
    [[nodiscard]] double timeAdvance(const Filter_Prob_Exp_State& state) const override {     
            return state.sigma;
    }
};

#endif