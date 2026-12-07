# Stock Market Simulation & Automated Trading Bot

**CS 542 — Design Patterns and Object-Oriented Analysis**  
**Group 6:** Juan Carlos Santos, Alan Hernandez, Jacob Banke

## Overview
A C++ and Qt desktop application that simulates a daily stock market exchange paired with an automated trading bot. Using historical closing prices loaded from CSV files across **83 trading days** (Aug 3 – Nov 27, 2026), the application tracks **6 company stocks** (`AMZN`, `GOOGL`, `META`, `MSFT`, `NFLX`, `NVDA`) and **3 ETFs** (`SPY`, `VTI`, `SCHD`). 

As the simulation advances day by day, an automated trading bot analyzes market momentum, manages funds and scheduled cash deposits through a banking subsystem, executes trades, and updates the Qt graphical interface in real time.

---

## Features
* **Simulated Stock Exchange:** Loads real historical closing prices from CSV files for 9 tickers separated into Company Stocks and ETFs.
* **Automated Trading Bot:** Evaluates daily stock momentum, ranks viable investment candidates, and automatically executes buy orders based on available capital.
* **Simplified Banking System:** Manages starting capital, tracks account balances, logs all transactions, and applies scheduled cash deposits on specific simulation days.
* **Interactive Qt GUI (`MainWindow`):**
  * Displays the current date, day counter (`Day X / 83`), available cash, and total portfolio value.
  * Live tables for **Company Stocks** and **ETFs** showing current prices and daily percentage changes.
  * Simulation controls (**Next Day**, **Auto Run / Pause**, **Run to End**, and **Reset Simulation**).
  * Real-time trade log and end-of-simulation performance summary (days elapsed, final value, total profit, and shares bought by ticker).

---

## Design Patterns Used
This project implements four object-oriented design patterns across the backend and GUI:

1. **Factory Method (`StockFactory`, `CsvStockFactory`, `Stock`, `CompanyStock`, `EtfStock`) — *Creational***  
   Decouples stock creation from `StockMarket`. `CsvStockFactory` reads the CSV data files and instantiates either a `CompanyStock` or `EtfStock` subclass depending on the ticker symbol.

2. **Observer (`Observer`, `StockMarket`, `TradingBot`, `MainWindow`) — *Behavioral***  
   Establishes a one-to-many dependency so that whenever `StockMarket::advanceDay()` moves the simulation forward, `notifyObservers()` automatically triggers `onNewDay(const StockMarket&)` on both `TradingBot` (to execute daily trades) and `MainWindow` (to refresh the UI tables, balances, and trade log).

3. **Facade (`Bank`, `Account`, `DepositSchedule`, `Log`) — *Structural***  
   Provides a simplified interface (`Bank`) for `TradingBot` and `Portfolio` to check affordability, withdraw/deposit funds, and process scheduled deposits without exposing the underlying `Account`, `DepositSchedule`, or `Log` classes.

4. **Strategy (`InvestmentStrategy`, `MomentumStrategy`) — *Behavioral***  
   Encapsulates the stock-selection algorithm behind the `InvestmentStrategy` interface (`decide(market, money)`). `MomentumStrategy` compares current prices against prior days, ranks upward-trending stocks by growth, and allocates available cash across top candidates—allowing strategies to be swapped without modifying `TradingBot`.

---

## Project Structure
```text
├── main.cpp                  # Application entry point (launches QApplication & MainWindow)
├── StockTradingApp.pro       # Qt qmake project configuration
├── data/                     # CSV files containing 83 days of historical stock/ETF prices
├── include/                  # Header files (.h) for GUI, Simulation, Market, Bot, and Patterns
└── src/                      # C++ source implementations (.cpp)
```

---

## How to Build and Run

### Prerequisites
* **Qt 6** (or Qt 5) with **Qt Widgets** module
* **Qt Creator** with a C++17 compatible compiler (e.g., MinGW 64-bit on Windows, Clang on macOS, or GCC on Linux)

### Steps
1. Clone the repository:
   ```bash
   git clone <repository-url>
   cd <repository-folder>
   ```
2. Open `StockTradingApp.pro` in **Qt Creator** and select your Desktop C++ kit.
3. Run **Build > Run qmake**, then click **Build > Run** (`Ctrl + R` / `Cmd + R`).
4. Ensure the `data/` folder containing the `.csv` files is present in the project directory (the app automatically searches parent directories from the build folder, or prompts you to select `data/` if not found).
