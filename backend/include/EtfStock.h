#ifndef ETFSTOCK_H
#define ETFSTOCK_H

#include "Stock.h"
//concrete products
//subclass inhert from Stock
//part of Factory pattern implemenation 
//represesnts a Etf's stock... VTI..VOO
//etf vs single company stock have differnt risk
class EtfStock : public Stock{
    public:
        //constructor
        EtfStock(const std::string& ticker);
        //returns stock's risk level
        double getRiskLevel() const;
};

#endif

