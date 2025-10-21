#ifndef ROOM_HPP
#define ROOM_HPP

#include <random>
#include <iostream>
#include "cadmium/modeling/devs/atomic.hpp"

using namespace cadmium;

struct Room_State {
    double sigma;
    //you can have as many state variables as you want/ need

    explicit Room_State(): sigma(1){
    }
};

#ifndef NO_LOGGING
std::ostream& operator<<(std::ostream &out, const Room_State& state) {
    out  << "{" << state.sigma << "}";
    return out;
}
#endif

class Room : public Atomic<Room_State> {
    public:

    //Declare your ports here

    Room(const std::string id) : Atomic<Room_State>(id, Room_State()) {
        //Constructor of your atomic model. Initialize ports here.
    }

    // inernal transition
    void internalTransition(Room_State& state) const override {
        //your internal transition function goes here
        state.sigma += 1;
    }

    // external transition
    void externalTransition(Room_State& state, double e) const override {
        //your external transition function hoes here
    }
    
    
    // output function
    void output(const Room_State& state) const override {
        //your output function goes here
    }

    // time_advance function
    [[nodiscard]] double timeAdvance(const Room_State& state) const override {     
            return state.sigma;
    }
};

#endif