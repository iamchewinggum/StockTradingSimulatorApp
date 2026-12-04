#include "MainWindow.h"
#include <QGroupBox>
#include <QGridLayout>
#include <QWidget>

MainWindow::MainWindow(){
    setWindowTitle("Stock Trading Simulator");
    resize(600,500);


    QGroupBox* DateBox = new QGroupBox("DateBox",this);
    QGroupBox* CompanyBox = new QGroupBox("Company stocks",this);
    QGroupBox* ETFBox = new QGroupBox("ETFs",this);
    QGroupBox* ButtonBox = new QGroupBox("ControlBox",this);
    QGroupBox* ResultsBox = new QGroupBox("ResultsBox",this);


    QWidget* central = new QWidget(this);
    setCentralWidget(central);
    QGridLayout* grid = new QGridLayout(central);
    grid->addWidget(DateBox,0,0,1,2);
    DateBox->setMaximumHeight(60);
    grid->addWidget(CompanyBox,1,0);
    grid->addWidget(ETFBox,1,1);
    grid->addWidget(ButtonBox,2,0,1,2);
    ButtonBox->setMaximumHeight(60);
    grid->addWidget(ResultsBox,3,0,1,2);

}