
#include "../include/Portfolio.h"
#include "../include/Bank.h"
#include "../include/StockMarket.h"
#include <string>
#include <iostream>
#include <map>
using namespace std;

class Bank;
class StockMarket;


void Portfolio::addShares(const std::string& abbr, int shares, double price)
{
    auto it = holdings.find(abbr); //Looks for the company on the map
    if(it != holdings.end())        //found we already own some
    {
        int oldShares = it->second.shares;
        double oldAvg = it->second.AvgBuyPrice;
        int newTotal = oldShares + shares;
        it->second.AvgBuyPrice = (oldShares * oldAvg + shares * price) / newTotal;
        it->second.shares = newTotal;

    }else //if not fouund first time buying
    {
        holdings[abbr] = Holds{shares, price};
    }

}   

bool Portfolio::removeShares(const std::string& abbr, int shares)
{
    auto it = holdings.find(abbr);
    if(it == holdings.end() || it->second.shares < shares)
    {
        return false;
    }

    it->second.shares -= shares;
    if(it->second.shares == 0)
    {
        holdings.erase(it);
    }
    return true;
}

int Portfolio::getShares(const std::string& abbr) const
{
    auto it = holdings.find(abbr);
    if(it != holdings.end())
    {
        return it->second.shares;
    }
    return 0;
}

bool Portfolio::hasShares(const std::string& abbr) const
{
    auto it = holdings.find(abbr);
    if(it == holdings.end())
    {
        return false;
    }
    return true;
}

double Portfolio::getHoldingValue(const StockMarket& market) const
{
    double total = 0.0; //running total
    for(const auto& entry : holdings) //go tthough every stock its own
    {
        double price = market.getPrice(entry.first); //todays price of this company abbr
        total += entry.second.shares * price;       //shares times todays price
    }

    return total;
}

double Portfolio::getProfit(const StockMarket& market, const Bank& bank) const
{
    double cash = bank.getBalanced();
    double stocks = getHoldingValue(market);
    double totalWorth = cash + stocks;
    double moneyPutIn = bank.getStartingMoney() + bank.getTotalDeposited();
    return totalWorth - moneyPutIn;

}