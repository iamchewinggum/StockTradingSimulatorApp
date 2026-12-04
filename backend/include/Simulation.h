#ifndef SIMULATION_H
#define SIMULATION_H

#include <string>
#include "StockMarket.h"

class TradingBot;

//Simulation runs the whole program
//creates market and trading bot
class Simulation{
    public:
        //loads stocks from dataFolder, creates bot with starting money
        Simulation(const std::string& dataFolder, double startingMoney);
        //unregisters and deletes bot
        ~Simulation();
        //copying is blocked
        Simulation(const Simulation&) = delete;
        Simulation& operator=(const Simulation&) = delete;
        //move market forward a day
        void advanceDay();
        //runs every remaining day 
        void runAll();
        //returns true on the last day
        bool isFinished()const;
        //GUI... prices and dates
        const StockMarket& getMarket() const;
        //access to bot, GUI...read results
        TradingBot& getBot();
        //lets the GUI register as an observer 
        void addObserver(Observer* o);
        //lets the GUI unregister
        void removeObserver(Observer* o);

    private:
        StockMarket market;
        TradingBot* bot;
};

#endif

