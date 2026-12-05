#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QTableWidget>
#include <QPushButton>
#include <QTextEdit>
#include <QTimer>

#include "Observer.h"
#include "Simulation.h"

class MainWindow : public QMainWindow, public Observer {
    Q_OBJECT

public:
    MainWindow();
    ~MainWindow();

    // called when the market moves to a new day
    void onNewDay(const StockMarket& market) override;

private slots:
    void onNextDayClicked();
    void onAutoRunClicked();
    void onRunAllClicked();
    void onResetClicked();

private:
    void buildLayout();
    void initSimulation();
    void updateUI();
    void displayFinalResults();
    bool isEtf(const std::string& ticker) const;
    QString getDataFolderPath() const;

    Simulation* sim;
    QTimer* timer;

    QLabel* dateLabel;
    QLabel* dayLabel;
    QLabel* cashLabel;
    QLabel* valueLabel;

    QTableWidget* companyTable;
    QTableWidget* etfTable;

    QPushButton* nextBtn;
    QPushButton* autoBtn;
    QPushButton* runAllBtn;
    QPushButton* resetBtn;

    QLabel* summaryLabel;
    QTextEdit* logBox;
};

#endif
