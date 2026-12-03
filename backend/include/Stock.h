#ifndef STOCK_H
#define STOCK_H

#include <string>
#include <vector>
//abstract product
//part of Factory pattern implemenation

class Stock{
    public:
        //constructor creates stock with given ticker
        Stock(const std::string& ticker);
        //destructor
        //runs in the subclass destructor 
        virtual ~Stock(){}
        //adds trading day of data
        void addPrice(const std::string& date, double close);
        //returns ticker
        std::string getTicker() const;
        //Num of trading days loaded
        int getNumDays() const;
        //closing price on day entered 
        double getPrice(int day) const;
        //date on day entered
        std::string getDate(int day) const;
        //pure virtual function to allow subclass to decide risk level for stock 
        virtual double getRiskLevel() const = 0;
    private:
        std::string ticker;
        //work together
        //information for day 
        std::vector<std::string> dates;
        std::vector<double> closes; 

};
#endif

