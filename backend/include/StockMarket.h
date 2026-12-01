#ifndef STOCKMARKET_H
#define STOCKMARKET_H

#include <map>
#include <string>
#include <vector>

class Stock;
class Observer;

class StockMarket{
public:
    StockMarket();
    ~StockMarket();

    void loadStocks(const std::string& dataFolder);//loads stocks form datafolder...builds objects 

    std::vector<std::string> getTickers() const;
    double getPrice(const std::string& ticker) const;
    std::vector<double> getPriceHistory(const std::string& ticker, int days) const;//gets all past prices 


    int getCurrentDay() const;
    int getTotalDays() const;
    std::string getCurrentDate() const;
    bool isFinished() const;
    void advanceDay();


    void addObserver(Observer* observer);
    void removeObserver(Observer* observer);

private:
    void notifyObservers();

    std::map<std::string, Stock*> stocks; //stocks owned by stockmarket 
    std::vector<Observer*> observers; //listeners bot,GUI
    int currentDay;
};
#endif