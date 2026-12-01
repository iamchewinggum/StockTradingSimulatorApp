#ifndef OBSERVER_H
#define OBSERVER_H

class StockMarket;

class Observer{
    public:
    virtual ~Observer() {}
    virtual void onNewDay(const StockMarket& market) = 0;

};
#endif