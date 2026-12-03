#ifndef CSVSTOCKFACTORY_H
#define CSVSTOCKFACTORY_H

#include "StockFactory.h"
#include <string>
//concrete creator 
//part of Factory pattern implementation 
//inhert from StockFactory 
class CsvStockFactory : public StockFactory{
    public:
        //constructor
        //remembers the folder that holds csv files
        CsvStockFactory(const std::string& dataFolder);
        //builds stock from datafolder
        Stock* createStock(const std::string& ticker);

    private:
        //true for ETF, sorts out Etf vs CompanyStock
        bool isEtf(const std::string& ticker) const;
        std::string dataFolder;

};

#endif

