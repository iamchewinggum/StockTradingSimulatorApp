#include "CompanyStock.h"
//constructor
CompanyStock:: CompanyStock(const std::string& ticker) : Stock(ticker){

}
//risk level for a CompanyStock
//more risk vs ETF stock 
double CompanyStock::getRiskLevel() const{
    return 0.8;
}

