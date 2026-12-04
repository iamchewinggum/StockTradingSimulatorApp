#ifndef MOMENTUMSTRATEGY_H
#define MOMENTUMSTRATEGY_H

#include <algorithm>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Bank.h"
#include "InvestmentStrategy.h"
#include "StockMarket.h"
#include "Trade.h"

class MomentumStrategy: public InvestmentStrategy
{
    private:
        std::unique_ptr<InvestmentStrategy> strategy;
    
    public:
        MomentumStrategy();
        std::vector<Trade> decide(const StockMarket& market, double money) const override;
};


#endif