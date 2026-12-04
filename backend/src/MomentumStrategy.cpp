#include <map>
#include <string>
#include <vector>
#include <algorithm>
#include "../include/MomentumStrategy.h"
#include "../include/StockMarket.h"


struct Candidate
{
    std::string ticker;
    double score;
    double price;
};


MomentumStrategy::MomentumStrategy() {}

std::vector<Trade> MomentumStrategy::decide(const StockMarket& market, double money) const
{
        std::vector<Candidate> Candidates;

        for(const std::string& ticker : market.getTickers())
        {
            double today = market.getPrice(ticker);
            std::vector<double> history = market.getPriceHistory(ticker, 5);

            if(history.empty()) continue;
            
            double oldPrice = history.front(); //if list doesnt start with the oldest use back() instead of front()
            if(oldPrice <= 0) continue;

            double growth = (today - oldPrice) / oldPrice;
            if(growth > 0)
            {
                Candidates.push_back({ticker,growth,today});
            }
        }
        std::vector<Trade> trades;
        if (Candidates.empty()) return trades; 

        //Biggest growth goes first
        std::sort(Candidates.begin(), Candidates.end(),
            [](const Candidate& a, const Candidate& b) { return a.score > b.score; });

        int picks = std::min<int>(3,Candidates.size());
        double budget = money / picks;

        for(int i = 0; i < picks; i++)
        {
            int shares = static_cast<int>(budget / Candidates[i].price);
            if(shares <= 0) continue;

            Trade t;
            t.abbr = Candidates[i].ticker;
            t.shares = shares;
            t.price = Candidates[i].price;
            t.day = market.getCurrentDay();
            t.isBuy = true;
            trades.push_back(t);
        }
    
    return trades;
}