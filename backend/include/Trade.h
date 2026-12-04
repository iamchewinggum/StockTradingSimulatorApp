#ifndef TRADE_H
#define TRADE_H

#include <string>

struct Trade{
    std::string abbr;
    int shares;
    double price;
    int day;
    bool isBuy;
};

#endif