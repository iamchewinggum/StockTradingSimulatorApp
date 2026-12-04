#ifndef TRADINGINFO_H
#define TRADINGINFO_H

#include <map>
#include <string>
#include <vector>
#include "Trade.h"

class TradingInfo
{
    public:
        void recordTrade(const Trade& trade);
        void recordDailyValue(double totalValue);
        void setProfit(double profit);

        const std::vector<Trade>& getTrades() const;
        const std::vector<double>& getDailyValues() const;
        std::map<std::string, int> getSharesBoughtBySymbol() const;
        int getDaysElapsed() const;
        double getProfit();

    private:
        std::vector<Trade> trades;
        std::vector<double> dailyValues;
        double profit = 0.0;

};

#endif