#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include "StockMarket.h"
#include <map>
#include <string>
#include <vector>
#include <iostream>
using namespace std;

class Bank;
class StockMarket;

class Portfolio
{
    public:
        struct Holds
        {
            int shares;
            double AvgBuyPrice;
        };

        void addShares(const std::string& abbr, int shares, double price);
        bool removeShares(const std::string& abbr, int shares);

        int getShares(const std::string& abbr) const;
        bool hasShares(const std::string& abbr) const;

        double getHoldingValue(const StockMarket& market) const;
        double getProfit(const StockMarket& market, const Bank& bank) const;

    private:
        map<std::string, Holds> holdings;
        
};

#endif