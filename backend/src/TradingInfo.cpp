#include "../include/TradingInfo.h"

void TradingInfo::recordDailyValue(double totalValue)
{
    dailyValues.push_back(totalValue);
}

void TradingInfo::recordTrade(const Trade& trade)
{
    trades.push_back(trade);
}

void TradingInfo::setProfit(double newprofit)
{
    profit = newprofit;
}   

const std::vector<Trade>& TradingInfo::getTrades() const
{
    return trades;
}

const std::vector<double>& TradingInfo::getDailyValues() const
{
    return dailyValues;
}   

std::map<std::string,int> TradingInfo::getSharesBoughtBySymbol() const
{
    std::map<std::string, int> result;
    for (const Trade& t : trades)
    {
        if (t.isBuy)
        {
            result[t.abbr] += t.shares;
        }
    }
    return result;
}

int TradingInfo::getDaysElapsed() const
{
    return static_cast<int>(dailyValues.size());
}

double TradingInfo::getProfit()
{
    return profit;
}