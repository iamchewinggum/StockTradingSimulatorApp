#include "MainWindow.h"
#include "TradingBot.h"
#include "TradingInfo.h"
#include "StockMarket.h"
#include "Trade.h"

#include <QGroupBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QCoreApplication>
#include <QDir>
#include <QFileDialog>

MainWindow::MainWindow() {
    setWindowTitle("Stock Trading Simulator");
    resize(850, 650);

    sim = nullptr;
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::onNextDayClicked);

    buildLayout();
    initSimulation();
}

MainWindow::~MainWindow() {
    if (sim != nullptr) {
        sim->removeObserver(this);
        delete sim;
    }
}

void MainWindow::buildLayout() {
    QGroupBox* DateBox = new QGroupBox("Date & Portfolio", this);
    QGroupBox* CompanyBox = new QGroupBox("Company stocks", this);
    QGroupBox* ETFBox = new QGroupBox("ETFs", this);
    QGroupBox* ButtonBox = new QGroupBox("ControlBox", this);
    QGroupBox* ResultsBox = new QGroupBox("ResultsBox", this);

    // top bar with date, day count, cash, and total portfolio value
    QHBoxLayout* dateLayout = new QHBoxLayout(DateBox);
    dateLabel = new QLabel("Date: --", DateBox);
    dayLabel = new QLabel("Day: 0 / 0", DateBox);
    cashLabel = new QLabel("Available Cash: $0.00", DateBox);
    valueLabel = new QLabel("Total Value: $0.00", DateBox);

    dateLayout->addWidget(dateLabel);
    dateLayout->addWidget(dayLabel);
    dateLayout->addStretch();
    dateLayout->addWidget(cashLabel);
    dateLayout->addSpacing(20);
    dateLayout->addWidget(valueLabel);

    // company stocks table
    QVBoxLayout* companyLayout = new QVBoxLayout(CompanyBox);
    companyTable = new QTableWidget(0, 3, CompanyBox);
    companyTable->setHorizontalHeaderLabels({"Ticker", "Current Price", "Daily Change"});
    companyTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    companyTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    companyLayout->addWidget(companyTable);

    // ETF table
    QVBoxLayout* etfLayout = new QVBoxLayout(ETFBox);
    etfTable = new QTableWidget(0, 3, ETFBox);
    etfTable->setHorizontalHeaderLabels({"Ticker", "Current Price", "Daily Change"});
    etfTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    etfTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    etfLayout->addWidget(etfTable);

    // control buttons
    QHBoxLayout* controlLayout = new QHBoxLayout(ButtonBox);
    nextBtn = new QPushButton("Next Day", ButtonBox);
    autoBtn = new QPushButton("Auto Run", ButtonBox);
    runAllBtn = new QPushButton("Run to End", ButtonBox);
    resetBtn = new QPushButton("Reset Simulation", ButtonBox);

    connect(nextBtn, &QPushButton::clicked, this, &MainWindow::onNextDayClicked);
    connect(autoBtn, &QPushButton::clicked, this, &MainWindow::onAutoRunClicked);
    connect(runAllBtn, &QPushButton::clicked, this, &MainWindow::onRunAllClicked);
    connect(resetBtn, &QPushButton::clicked, this, &MainWindow::onResetClicked);

    controlLayout->addWidget(nextBtn);
    controlLayout->addWidget(autoBtn);
    controlLayout->addWidget(runAllBtn);
    controlLayout->addWidget(resetBtn);

    // results summary and trade log
    QVBoxLayout* resultsLayout = new QVBoxLayout(ResultsBox);
    summaryLabel = new QLabel("Click Next Day or Auto Run to start trading.", ResultsBox);
    summaryLabel->setWordWrap(true);

    logBox = new QTextEdit(ResultsBox);
    logBox->setReadOnly(true);

    resultsLayout->addWidget(summaryLabel);
    resultsLayout->addWidget(logBox);

    // main window grid
    QWidget* central = new QWidget(this);
    setCentralWidget(central);
    QGridLayout* grid = new QGridLayout(central);
    grid->addWidget(DateBox, 0, 0, 1, 2);
    DateBox->setMaximumHeight(65);
    grid->addWidget(CompanyBox, 1, 0);
    grid->addWidget(ETFBox, 1, 1);
    grid->addWidget(ButtonBox, 2, 0, 1, 2);
    ButtonBox->setMaximumHeight(65);
    grid->addWidget(ResultsBox, 3, 0, 1, 2);
}

QString MainWindow::getDataFolderPath() const {
    // search parent folders from the build output directory to locate /data
    QDir dir(QCoreApplication::applicationDirPath());
    for (int i = 0; i < 6; i++) {
        if (dir.exists("data")) {
            QDir dataDir(dir.filePath("data"));
            if (!dataDir.entryList({"*.csv"}, QDir::Files).isEmpty()) {
                return dataDir.absolutePath();
            }
        }
        if (dir.exists("backend/data")) {
            QDir dataDir(dir.filePath("backend/data"));
            if (!dataDir.entryList({"*.csv"}, QDir::Files).isEmpty()) {
                return dataDir.absolutePath();
            }
        }
        if (!dir.cdUp()) break;
    }

    QString chosen = QFileDialog::getExistingDirectory(nullptr, "Select data folder");
    return chosen.isEmpty() ? "data" : chosen;
}

void MainWindow::initSimulation() {
    timer->stop();
    autoBtn->setText("Auto Run");

    if (sim != nullptr) {
        sim->removeObserver(this);
        delete sim;
        sim = nullptr;
    }

    QString dataFolder = getDataFolderPath();
    sim = new Simulation(dataFolder.toStdString(), 10000.0);
    sim->addObserver(this);

    logBox->clear();
    summaryLabel->setText("Simulation initialized with $10,000.00 starting capital.");

    nextBtn->setEnabled(true);
    autoBtn->setEnabled(true);
    runAllBtn->setEnabled(true);

    updateUI();
}

void MainWindow::onNewDay(const StockMarket& /*market*/) {
    updateUI();
}

bool MainWindow::isEtf(const std::string& ticker) const {
    return (ticker == "SPY" || ticker == "VTI" || ticker == "SCHD" ||
            ticker == "QQQ" || ticker == "VOO" || ticker == "IVV");
}

void MainWindow::updateUI() {
    if (sim == nullptr) return;

    const StockMarket& market = sim->getMarket();
    TradingBot& bot = sim->getBot();

    dateLabel->setText("Date: " + QString::fromStdString(market.getCurrentDate()));
    dayLabel->setText("Day: " + QString::number(market.getCurrentDay() + 1) +
                      " / " + QString::number(market.getTotalDays()));
    cashLabel->setText("Available Cash: $" + QString::number(bot.getCash(), 'f', 2));
    valueLabel->setText("Total Value: $" + QString::number(bot.getTotalValue(), 'f', 2));

    companyTable->setRowCount(0);
    etfTable->setRowCount(0);

    std::vector<std::string> tickers = market.getTickers();
    for (int i = 0; i < (int)tickers.size(); i++) {
        std::string ticker = tickers[i];
        double price = market.getPrice(ticker);
        std::vector<double> history = market.getPriceHistory(ticker, 2);

        double changePct = 0.0;
        if (history.size() >= 2 && history[0] > 0.0) {
            changePct = ((price - history[0]) / history[0]) * 100.0;
        }

        QTableWidget* table = isEtf(ticker) ? etfTable : companyTable;
        int row = table->rowCount();
        table->insertRow(row);

        table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(ticker)));
        table->setItem(row, 1, new QTableWidgetItem("$" + QString::number(price, 'f', 2)));

        QString sign = (changePct >= 0.0) ? "+" : "";
        QTableWidgetItem* changeItem = new QTableWidgetItem(sign + QString::number(changePct, 'f', 2) + "%");
        changeItem->setForeground(changePct >= 0.0 ? Qt::darkGreen : Qt::red);
        table->setItem(row, 2, changeItem);
    }

    // print trade history
    const std::vector<Trade>& trades = bot.getTradingInfo().getTrades();
    logBox->clear();
    for (int i = 0; i < (int)trades.size(); i++) {
        const Trade& t = trades[i];
        QString action = t.isBuy ? "BUY " : "SELL ";
        QString entry = "[Day " + QString::number(t.day + 1) + "] " + action +
                        QString::number(t.shares) + " shares of " +
                        QString::fromStdString(t.abbr) + " @ $" +
                        QString::number(t.price, 'f', 2);
        logBox->append(entry);
    }

    if (sim->isFinished()) {
        timer->stop();
        autoBtn->setText("Auto Run");
        nextBtn->setEnabled(false);
        autoBtn->setEnabled(false);
        runAllBtn->setEnabled(false);
        displayFinalResults();
    }
}

void MainWindow::displayFinalResults() {
    TradingBot& bot = sim->getBot();
    TradingInfo info = bot.getTradingInfo();

    std::map<std::string, int> bought = info.getSharesBoughtBySymbol();
    QString sharesText;
    for (auto it = bought.begin(); it != bought.end(); ++it) {
        sharesText += QString::fromStdString(it->first) + ": " +
                      QString::number(it->second) + " shares | ";
    }
    if (sharesText.isEmpty()) {
        sharesText = "None";
    }

    summaryLabel->setText(
        "SIMULATION COMPLETE — Days Elapsed: " + QString::number(info.getDaysElapsed()) +
        " | Final Value: $" + QString::number(bot.getTotalValue(), 'f', 2) +
        " | Total Profit: $" + QString::number(info.getProfit(), 'f', 2) +
        "\nShares Bought: " + sharesText
    );
}

void MainWindow::onNextDayClicked() {
    if (sim != nullptr && !sim->isFinished()) {
        sim->advanceDay();
    }
}

void MainWindow::onAutoRunClicked() {
    if (timer->isActive()) {
        timer->stop();
        autoBtn->setText("Auto Run");
    } else {
        timer->start(250);
        autoBtn->setText("Pause");
    }
}

void MainWindow::onRunAllClicked() {
    timer->stop();
    autoBtn->setText("Auto Run");
    if (sim != nullptr && !sim->isFinished()) {
        sim->runAll();
    }
}

void MainWindow::onResetClicked() {
    initSimulation();
}
