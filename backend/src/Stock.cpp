#include "Stock.h"
//constructor 
//stores ticker
Stock::Stock(const std::string& ticker){
    this->ticker = ticker;
}

//adds one trading day of data
void Stock::addPrice(const std::string& date, double close){
    dates.push_back(date);
    closes.push_back(close); 
}
//returns the ticker
std::string Stock::getTicker() const{
    return ticker;
}
//Number of trading days 
int Stock::getNumDays() const{
    return closes.size();
}
//closing price on the given day
double Stock::getPrice(int day) const{
    return closes[day];
}
//Date on given day
std::string Stock::getDate(int day) const{
    return dates[day];
}

