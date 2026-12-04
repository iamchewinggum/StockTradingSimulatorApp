#ifndef BANK_H
#define BANK_H

#include <map>
#include <string>
#include <vector>
#include <iostream>

class Account
{
    public:
        explicit Account(double startM);
        double getBalance() const;
        void add(double amount);
        bool remove(double amount);
    private:
        double balance;
};

class DepositSchedule
{
    public:
        void addDeposit(int day ,double amount);
        double getDepositForDay(int day) const;

    private:
        std::map<int,double> deposits;
};

class Log
{
    public:
        void record(int day, const std::string& type, double amount);
        void print() const;
    private:
        struct Entry{ int day; std::string type; double amount; };
        std::vector<Entry> entries;
};


//FACADE
class Bank
{
    public:
        explicit Bank(double start);

        void ScheduleADeposit(int day,double ammount);
        void nextDay(int day);

        double getBalanced() const;
        bool canAfford(double amount) const;
        bool withdraw(double amount);
        void deposit(double amount);

        double getStartingMoney()const;
        double getTotalDeposited() const;
        void printLog() const;
        
    private:
        Account account;
        DepositSchedule schedule;
        Log log;
        double startingMoney;
        double totalDeposited;
        int currentDay;
};

#endif