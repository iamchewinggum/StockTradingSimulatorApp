#ifndef TRADINGBOT_H
#define TRADINGBOT_H

#include <memory>
#include "Observer.h"
#include "Bank.h"
#include "Portfolio.h"
#include "InvestmentStrategy.h"
#include "TradingInfo.h"



class TradingBot : public Observer 
{
public:
    explicit TradingBot(double startingMoney);
    void onNewDay(const StockMarket& market) override;
    // result getters here
    double getCash();
    double getTotalValue();
    const TradingInfo& getTradingInfo() const;

    private:
    Bank bank;
    Portfolio portfolio;
    std::unique_ptr<InvestmentStrategy> strategy;
    TradingInfo info;
    double totalValue;

};
#endif