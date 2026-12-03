#ifndef OBSERVER_H
#define OBSERVER_H

class StockMarket;
//interface (observer pattern)
//abstract class
//part of Observer pattern implementation
class Observer{
    public:
    //virtual deconstructor
    virtual ~Observer() {}
    //pure virtual function 
    //new trading day 
    virtual void onNewDay(const StockMarket& market) = 0;

};
#endif 

