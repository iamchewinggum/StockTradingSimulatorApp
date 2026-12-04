#include "../include/Bank.h"
#include <iostream>


//ACCOUNT CLASS
Account:: Account(double startM) {balance = startM;}
double Account::getBalance() const {return balance;}
void Account::add(double amount) {balance += amount;}
bool Account::remove(double amount)
{
    if (amount > balance)
    {
        return false;
    }
    balance -= amount;
    return true;
}


//DEPOSITSCHEDULE CLASS
void DepositSchedule::addDeposit(int day,double amount) {deposits[day] += amount;}
double DepositSchedule::getDepositForDay(int day) const
{
    auto it = deposits.find(day);
    if(it == deposits.end())
    {
        return 0.0;          //no deposit on that day
    }else{
        return it->second;   //planned amount
    }
}


//LOG CLASS
void Log::record(int day, const std::string& type, double amount) {entries.push_back({day,type, amount});}
void Log::print() const
{
    for(const auto& e : entries)
    {
        std::cout << "Day" << e.day << ": " << e.type << "$ " << e.amount << "\n";
    }
}


//BANK CLASS
Bank::Bank(double start) : account(start), startingMoney(start), totalDeposited(0.0), currentDay(0) {}
void Bank::ScheduleADeposit(int day, double amount) {schedule.addDeposit(day, amount);}
void Bank::nextDay(int day)
{
    currentDay = day;                                   //remember the day 
    double amount = schedule.getDepositForDay(day);     //is there a deposit for today
    if(amount > 0)                                      
    {
        account.add(amount);                            //put the money on the account
        totalDeposited += amount;                       //total of free money
        log.record(day, "Planned deposit", amount);     //write it in the log for history 
    }
}
double Bank::getBalanced() const {return account.getBalance();}
bool Bank::canAfford(double amount) const {return account.getBalance() >= amount;} //return true if the balance is at least amount
bool Bank::withdraw(double amount)
{
    if(!account.remove(amount)) return false;           //if not enough momnney stop and return false
    log.record(currentDay, "Withdraw (buy)" , amount);  //if yes put it on the log
    return true;                                        
}
void Bank::deposit(double amount)
{
    account.add(amount);                                //add the sale money
    log.record(currentDay, "Deposit (sell)", amount);   //wirte it on history
}
double Bank::getStartingMoney() const {return startingMoney;}
double Bank::getTotalDeposited() const {return totalDeposited;}
void Bank::printLog() const {log.print();}