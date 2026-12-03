#include "CsvStockFactory.h"
#include "Stock.h"
#include "CompanyStock.h"
#include "EtfStock.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
//concrete creator
//part of Factory pattern implementation
//stores data folder path for later 
CsvStockFactory::CsvStockFactory(const std::string& dataFolder){
    this->dataFolder = dataFolder;
}


//builds stock for ticker entered
//returns nullptr if ticker is not in datafolder
//
Stock* CsvStockFactory::createStock(const std::string& ticker){
    
    std::string path = dataFolder + "/" + ticker + ".csv";

    std::ifstream file(path);
    if (!file){
        std::cout<< "Failed to open CSV file: " << path << "\n";
        return nullptr;
    }
    //factory chooses the concrete subclass
    Stock* stock;

    if(isEtf(ticker)){
        //creating Etfstock 
        stock = new EtfStock(ticker);
    }else{
        //creating CompanyStock
        stock = new CompanyStock(ticker);
    }
    std::string line;
    //skip the header row (Data,Open,High,Low,Volume)
    std::getline(file, line);

    while(std::getline(file, line)){
        //split this row on commas
        std::stringstream ss(line);
        std::vector<std::string> fields;
        std::string field;
        while (std::getline(ss, field, ',')){
            fields.push_back(field);
        }
        if (fields.size() < 5){
            //skip blank
            continue;
        }
        try{
            //converting string to num 
            double close = std::stod(fields[4]);
            stock->addPrice(fields[0], close);

        } catch(...){
            continue;
        }
    }
    return stock;
}

//true if ETF false stock for Company stock
bool CsvStockFactory::isEtf(const std::string& ticker) const{
    return ticker == "SPY" || ticker == "VTI" || ticker == "SCHD";
}