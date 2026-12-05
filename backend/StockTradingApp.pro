QT += widgets
CONFIG += c++17
TEMPLATE = app
TARGET = StockTradingApp

INCLUDEPATH += include backend/include

SOURCES += \
    main.cpp \
    src/MainWindow.cpp \
    src/Bank.cpp \
    src/CompanyStock.cpp \
    src/CsvStockFactory.cpp \
    src/EtfStock.cpp \
    src/MomentumStrategy.cpp \
    src/Portfolio.cpp \
    src/Simulation.cpp \
    src/Stock.cpp \
    src/StockMarket.cpp \
    src/TradingBot.cpp \
    src/TradingInfo.cpp

HEADERS += \
    include/MainWindow.h \
    include/Bank.h \
    include/CompanyStock.h \
    include/CsvStockFactory.h \
    include/EtfStock.h \
    include/InvestmentStrategy.h \
    include/MomentumStrategy.h \
    include/Observer.h \
    include/Portfolio.h \
    include/Simulation.h \
    include/Stock.h \
    include/StockFactory.h \
    include/StockMarket.h \
    include/Trade.h \
    include/TradingBot.h \
    include/TradingInfo.h
