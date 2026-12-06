#include "../include/TradingBot.h"
#include <memory>

#include "../include/TradingBot.h"
#include "../include/StockMarket.h"
#include "../include/MomentumStrategy.h"


TradingBot::TradingBot(double startingMoney) : bank(startingMoney),
strategy(std::make_unique<MomentumStrategy>()), totalValue(startingMoney)
{
    bank.ScheduleADeposit(10, 500.0);
    bank.ScheduleADeposit(20, 500.0);
}

void TradingBot::onNewDay(const StockMarket& market)
{
    int day = market.getCurrentDay();

    bank.nextDay(day); //the planned deposit get here, if there is one today

    if(market.isFinished())
    {
        for(const std::string& ticker: market.getTickers())
        {
            int owned = portfolio.getShares(ticker);
            if(owned > 0)
            {
                double price = market.getPrice(ticker);
                portfolio.removeShares(ticker,owned);
                bank.deposit(owned * price);
                info.recordTrade(Trade{ticker,owned,price,day,false});
            }
        }
    }else{
        std::vector<Trade> plan = strategy->decide(market,bank.getBalanced());
        for(const Trade& t : plan)
        {
            double cost = t.shares * t.price;
            if(bank.canAfford(cost))        //is there cash for the buy
            {
                bank.withdraw(cost);        //takes the money out
                portfolio.addShares(t.abbr, t.shares, t.price); //add teh shres
                info.recordTrade(t);    //write it in the history
            }
        }
    }
    totalValue = bank.getBalanced() + portfolio.getHoldingValue(market);
    info.recordDailyValue(totalValue);

    if(market.isFinished())
    {
        info.setProfit(portfolio.getProfit(market,bank));
    }

}

double TradingBot::getCash()
{
    return bank.getBalanced();
}

double TradingBot::getTotalValue()
{
    return totalValue;
}

const TradingInfo& TradingBot::getTradingInfo() const
{
    return info;
}