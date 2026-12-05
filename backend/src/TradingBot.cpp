#include "../include/TradingBot.h"
#include "../include/TradingInfo.h"
#include "../include/StockMarket.h"
#include "../include/MomentumStrategy.h"
#include <memory>

TradingBot::TradingBot(double startingMoney) : bank(startingMoney),
      strategy(std::make_unique<MomentumStrategy>()),
      totalValue(startingMoney) {
        //planned deposits
        bank.ScheduleADeposit(10, 500.0);
        bank.ScheduleADeposit(20, 500.0);
      }

void TradingBot::onNewDay(const StockMarket& market) {
    int day = market.getCurrentDay();
    bank.nextDay(day);

    if (market.isFinished()) {
        // sell all remaining shares on the last day to take home profit
        std::vector<std::string> tickers = market.getTickers();
        for (int i = 0; i < (int)tickers.size(); i++)
        {
            std::string ticker = tickers[i];
            int owned = portfolio.getShares(ticker);
            if (owned > 0)
            {
                double price = market.getPrice(ticker);
                if (portfolio.removeShares(ticker, owned))
                {
                    bank.deposit(owned * price);
                    info.recordTrade(Trade{ticker, owned, price, day, false});
                }
            }
        }
    }
    else {
        //get trade decisions from the active strategy
        std::vector<Trade> plan = strategy->decide(market, bank.getBalanced());
        
        for (int i = 0; i < (int)plan.size(); i++)
        {
            Trade t = plan[i];
            if (t.shares <= 0)
                continue;

            double cost = t.shares * t.price;
            if (t.isBuy && bank.canAfford(cost) && bank.withdraw(cost))
            {
                portfolio.addShares(t.abbr, t.shares, t.price);
                info.recordTrade(t);
            }
        }
    }
    //update total value and profit stats for the GUI
    totalValue = bank.getBalanced() + portfolio.getHoldingValue(market);
    info.recordDailyValue(totalValue);
    info.setProfit(portfolio.getProfit(market, bank));
}

double TradingBot::getCash() {
    return bank.getBalanced();
}

double TradingBot::getTotalValue() {
    return totalValue;
}

const TradingInfo& TradingBot::getTradingInfo() const {
    return info;
}
