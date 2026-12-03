#ifndef COMPANYSTOCK_H
#define COMPANYSTOCK_H

#include "Stock.h"
//concrete class 
//subclass inhert from Stock
//part of Factory pattern implemenation 
//represesnts a company's stock... tesla, google, amazon 
//single company stock vs etf stock have differnt rishk  
class CompanyStock : public Stock{
    public:
    //constructor
    CompanyStock(const std::string& ticker);
    //returns stock's risk level
    double getRiskLevel() const;
};

#endif
