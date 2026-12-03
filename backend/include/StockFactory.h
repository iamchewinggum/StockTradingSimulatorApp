#ifndef STOCKFACTORY_H
#define STOCKFACTORY_H

#include <string> 

class Stock;
//abstract creator
//part of Factory implementation

class StockFactory{
    public:
        //virtual destructor 
        //runs subclass destructor
        virtual ~StockFactory(){}
        //pure virtual function 
        //builds stock and returns stock for ticker entered
        virtual Stock* createStock(const std::string& ticker) = 0;

   

};
#endif