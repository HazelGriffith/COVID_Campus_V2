#ifndef PERSON_HPP
#define PERSON_HPP

#include <random>
#include <iostream>
#include "cadmium/modeling/devs/atomic.hpp"

using namespace cadmium;

struct Person_State {
    double sigma;
    //you can have as many state variables as you want/ need

    explicit Person_State(): sigma(1){
    }
};

#ifndef NO_LOGGING
std::ostream& operator<<(std::ostream &out, const Person_State& state) {
    out  << "{" << state.sigma << "}";
    return out;
}
#endif

class Person : public Atomic<Person_State> {
    public:

    //Declare your ports here

    Person(const std::string id) : Atomic<Person_State>(id, Person_State()) {
        //Constructor of your atomic model. Initialize ports here.
    }

    // inernal transition
    void internalTransition(Person_State& state) const override {
        //your internal transition function goes here
        state.sigma += 1;
    }

    // external transition
    void externalTransition(Person_State& state, double e) const override {
        //your external transition function hoes here
    }
    
    
    // output function
    void output(const Person_State& state) const override {
        //your output function goes here
    }

    // time_advance function
    [[nodiscard]] double timeAdvance(const Person_State& state) const override {     
            return state.sigma;
    }
};

#endif