#ifndef STOCKMARKET_H
#define STOCKMARKET_H

#include <map>
#include <string>
#include <vector>

class Stock;
class Observer;
//observer pattern implemented here
//observers tradingbot...GUI
//Subject in Observer pattern
//builds stocks using factory pattern 
class StockMarket{
public:
    StockMarket();
    //deletes stocks market owns
    ~StockMarket();
    //loads stocks form datafolder...so that factory can build objects
    void loadStocks(const std::string& dataFolder);
    //a list of tickers
    std::vector<std::string> getTickers() const;
    //closing price of toadys date
    double getPrice(const std::string& ticker) const;
    //gets all past prices 
    std::vector<double> getPriceHistory(const std::string& ticker, int days) const;

    //today's day number 
    int getCurrentDay() const;
    //number of trading days in data
    int getTotalDays() const;
    //todays date
    std::string getCurrentDate() const;
    //returns true when currentDay reaches the last day of data
    bool isFinished() const;
    //moves to next day...notifies observers
    void advanceDay();

    //observer pattern 
    //register a listener
    void addObserver(Observer* observer);
    //remove a listener
    void removeObserver(Observer* observer);

private:
    //part of observer pattern 
    //tells every observer a new day started
    void notifyObservers();
    //stocks owned by stockmarket
    std::map<std::string, Stock*> stocks;  
    //listeners bot,GUI
    std::vector<Observer*> observers; 
    int currentDay;
};
#endif 