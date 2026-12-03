#include "StockMarket.h"
#include "Stock.h"
#include "Observer.h"
#include "CsvStockFactory.h"
#include <algorithm>
#include <iostream>
//Subject (StockMarket)

    //destructor 
    //deletes everystock
StockMarket::~StockMarket(){
    for(auto& pair : stocks){
        delete pair.second;
    }
}
    //constructor
    //simulation starts on day 0
    StockMarket::StockMarket(){
        currentDay = 0;
    }

    //builds every stock using factory 
    void StockMarket::loadStocks(const std::string& dataFolder){
        CsvStockFactory factory(dataFolder);
        std::vector<std::string> tickers = {"AMZN", "GOOGL", "META", "MSFT", "NFLX", "NVDA", "SPY", "VTI", "SCHD"};
        for (int i = 0; i < tickers.size(); i ++){
            Stock* s = factory.createStock(tickers[i]);
            if(s != nullptr){
                stocks[tickers[i]] = s;
            }
        }
    }
    //returns the ticker of every stock that loaded
    std::vector<std::string> StockMarket::getTickers() const{
        std::vector<std::string> tickers;
        for (const auto& pair : stocks){
            tickers.push_back(pair.first);
        }
        return tickers;
    }

    //closing price of ticker on current day
    double StockMarket::getPrice(const std::string& ticker) const{
        auto it = stocks.find(ticker);
        if(it == stocks.end()){
            std::cout << "Unknown ticker: " << ticker << "\n";
            return 0.0;
        }
        return it->second->getPrice(currentDay);
    }
    //last days closing prices up to current 
    std::vector<double> StockMarket::getPriceHistory(const std::string& ticker, int days) const{
        std::vector<double> history;
        auto it = stocks.find(ticker);
        if(it == stocks.end()){
            std::cout << "Unknown ticker: " << ticker << "\n";
            return history;
        }
        int start = std::max(0, currentDay - days + 1);
        for(int i = start; i <= currentDay; i++){
            history.push_back(it->second->getPrice(i));
        }
        return history;

    }
    //todays day number
    int StockMarket::getCurrentDay()const{
        return currentDay;
    }

    //number of trading days in data
    int StockMarket::getTotalDays()const{
        if(stocks.empty()){
            return 0;
        }
        return stocks.begin()->second->getNumDays();
    }

    //todays date
    std::string StockMarket::getCurrentDate()const{
        if(stocks.empty()){
            return "";
        }
        return stocks.begin()->second->getDate(currentDay);
    }
    

    //true on last day of data when no more days
    bool StockMarket::isFinished()const{
        return currentDay >= getTotalDays() - 1;
    }
    //moves to the next trading day
    //tells all observer
    void StockMarket::advanceDay(){
        if(isFinished()){
            return;
        }
        currentDay++;
        notifyObservers();
    }
    //part of observer pattern
    //registers a listener-> tradingbot,GUI
    void StockMarket::addObserver(Observer* observer){
        observers.push_back(observer);
    }

    //part of observer pattern 
    //stops notifying a listener
    void StockMarket::removeObserver(Observer* observer){
        auto it = std::find(observers.begin(), observers.end(), observer);
        if(it != observers.end()){
            observers.erase(it);
        }
    }
    //part of observer pattern
    //notifies observer of new trading day
    void StockMarket::notifyObservers(){
        for(int i = 0; i < observers.size(); i++){
            observers[i]->onNewDay(*this);
        }

    }
   


