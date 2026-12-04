#include "../include/TradingBot.h"
#include <memory>

#include "TradingInfo.h"
#include "../include/StockMarket.h"
#include "../include/MomentumStrategy.h"


TradingBot::TradingBot(double startingMoney) : bank(startingMoney),
strategy(std::make_unique<MomentumStrategy>()), totalValue(startingMoney) {}

void TradingBot::onNewDay(const StockMarket& market)
{

}

double TradingBot::getCash()
{
    return 0.0;
}

double TradingBot::getTotalValue()
{
    return 0.0;
}

const TradingInfo& TradingBot::getTradingInfo() const
{
    return info;
}