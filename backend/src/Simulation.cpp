#include "Simulation.h"
#include "TradingBot.h"
//builds stockmarket and bot
//registers bot (observer)
Simulation::Simulation(const std::string& dataFolder, double startingMoney){
    market.loadStocks(dataFolder);

    bot = new TradingBot(startingMoney);
    market.addObserver(bot);
}
        
//unregisters bot and deletes it 
Simulation::~Simulation(){
    market.removeObserver(bot);
    delete bot;
}

//moves market forward day
void Simulation::advanceDay(){
    market.advanceDay();
}
//runs every remaining day
void  Simulation::runAll(){
    while(!market.isFinished()){
        advanceDay();
    }
}
//true on the last day of data
bool  Simulation::isFinished()const{
    return market.isFinished();
}
//GUI... prices and dates
const StockMarket&  Simulation::getMarket() const{
    return market;
}
 //access to bot, GUI...read results
TradingBot&  Simulation::getBot(){
    return *bot;
}

void Simulation::addObserver(Observer* o){
    market.addObserver(o);
}

void Simulation::removeObserver(Observer* o){
    market.removeObserver(o);
}