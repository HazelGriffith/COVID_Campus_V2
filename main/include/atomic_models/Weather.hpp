#ifndef WEATHER_HPP
#define WEATHER_HPP

#include <random>
#include <iostream>
#include "cadmium/modeling/devs/atomic.hpp"

#include "../data_structures/WeatherInfo.hpp"

using namespace cadmium;
using namespace std;
using namespace decision_maker_behaviour_structures;

struct Weather_State {
    double sigma;
    int timeRemaining;
    WeatherInfo weatherValue;

    explicit Weather_State(): sigma(1), timeRemaining(0){
    }
};

#ifndef NO_LOGGING
std::ostream& operator<<(std::ostream &out, const Weather_State& state) {
    os << "Weather Value: " << state.weatherValue.newState << " Prev Value: " << state.weatherValue.prevState;
    return os;
}
#endif

class Weather : public Atomic<Weather_State> {
    public:

    Port<PersonInfo> inToWeather;
    Port<PersonInfo> outFromFilter;

    string roomID;
    
    //Declare your ports here

    atomic_model(const string id, string roomID_in) : Atomic<Weather_State>(id, Weather_State()) {
        inToFilter = addInPort<PersonInfo>("In_To_Filter")
        outFromFilter = addOutPort<PersonInfo>("Out_From_Filter")

        roomID = roomID_in;
        state.msgs_passing_filter.clear();
    }

    // inernal transition
    void internalTransition(Weather_State& state) const override {
        //your internal transition function goes here
        state.sigma += 1;
    }

    // external transition
    void externalTransition(Weather_State& state, double e) const override {
        //your external transition function hoes here
    }
    
    
    // output function
    void output(const Weather_State& state) const override {
        //your output function goes here
    }

    // time_advance function
    [[nodiscard]] double timeAdvance(const Weather_State& state) const override {     
            return state.sigma;
    }
};

#endif