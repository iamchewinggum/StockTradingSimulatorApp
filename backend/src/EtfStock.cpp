#include "EtfStock.h"
//constructor
EtfStock::EtfStock(const std::string& ticker) : Stock(ticker){}
//risk level for a EtfStock
//less risk vs Company stock 
double EtfStock::getRiskLevel()const{
    return 0.3;
}
