#pragma once

#include <QMainWindow>

class QLabel;
class QPushButton;
class QVBoxLayout;
class QScrollArea;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void refreshDashboard();

    void logDeepStudy();
    void logShallowStudy();
    void logScrolling();
    void logStudy();
    void logGamingSolo();
    void logGamingTogether();
    void logReading();
    void logGym();
    void logWater();
    void logWaterDorm();
    void logLecture();
    void logTutorial();
    void logBed();
    void logWake();
    void logOneTime();
    void resetDay();

private:
    QLabel* dashboardLabel;
    QScrollArea* scrollArea;
    
};

