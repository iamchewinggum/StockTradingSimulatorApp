#ifndef INVESTMENTSTRATEGY_H
#define INVESTMENTSTRATEGY_H

#include <vector>
#include "StockMarket.h"
#include "Trade.h"



class InvestmentStrategy {
    public:
        virtual ~InvestmentStrategy() = default;
        virtual std::vector<Trade> decide(const StockMarket& market, double money) const = 0;
};

#endif