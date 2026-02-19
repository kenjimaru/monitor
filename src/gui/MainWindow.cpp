#include "MainWindow.hpp"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QInputDialog>
#include <QScrollArea>
#include <QGroupBox>
#include <QApplication>
#include <QScreen>

#include <QMessageBox>

#include "../core/storage.hpp"
#include "../core/scoring.hpp"
#include "../core/time.hpp"

// Style helper
static QString getButtonStyle(const QString& color = "#4CAF50") {
    return QString("QPushButton { background-color: %1; color: white; border: none; "
                   "border-radius: 4px; padding: 8px; font-weight: bold; }"
                   "QPushButton:hover { background-color: %2; }"
                   "QPushButton:pressed { background-color: %3; }")
            .arg(color)
            .arg(color.left(7) == "#4CAF50" ? "#45a049" : 
                 color.left(7) == "#2196F3" ? "#0b7dda" :
                 color.left(7) == "#FF9800" ? "#e68900" :
                 color.left(7) == "#9C27B0" ? "#8a1fa0" : "#cccccc")
            .arg(color.left(7) == "#4CAF50" ? "#3d8b40" :
                 color.left(7) == "#2196F3" ? "#0a5fc9" :
                 color.left(7) == "#FF9800" ? "#d97f00" :
                 color.left(7) == "#9C27B0" ? "#6d1e7a" : "#999999");
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("📚 Student Motivation Monitor");
    
    // Set reasonable window size
    QScreen *screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    resize(screenGeometry.width() * 0.8, screenGeometry.height() * 0.85);

    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(12, 12, 12, 12);

    // ========== DASHBOARD SECTION ==========
    dashboardLabel = new QLabel("Loading...");
    dashboardLabel->setStyleSheet("font-size: 14px; line-height: 1.8; background-color: #f5f5f5; "
                                  "border-radius: 6px; padding: 16px; color: #333;");
    dashboardLabel->setWordWrap(true);
    
    scrollArea = new QScrollArea;
    scrollArea->setWidget(dashboardLabel);
    scrollArea->setWidgetResizable(true);
    scrollArea->setMaximumHeight(250);
    scrollArea->setStyleSheet("QScrollArea { border: 1px solid #ddd; border-radius: 4px; }");
    
    mainLayout->addWidget(scrollArea);

    // ========== STUDY SECTION ==========
    QGroupBox *studyGroup = new QGroupBox("📖 Study & Focus");
    studyGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 12px; }");
    QHBoxLayout *studyLayout = new QHBoxLayout;
    
    QPushButton *deepBtn = new QPushButton("Deep Study");
    deepBtn->setStyleSheet(getButtonStyle("#4CAF50"));
    studyLayout->addWidget(deepBtn);
    
    QPushButton *shallowBtn = new QPushButton("Shallow Study");
    shallowBtn->setStyleSheet(getButtonStyle("#4CAF50"));
    studyLayout->addWidget(shallowBtn);
    
    QPushButton *scrollBtn = new QPushButton("Scrolling");
    scrollBtn->setStyleSheet(getButtonStyle("#FF6B6B"));
    studyLayout->addWidget(scrollBtn);

    QPushButton *studyBtn = new QPushButton("Study");
    studyBtn->setStyleSheet(getButtonStyle("#4CAF50"));
    studyLayout->addWidget(studyBtn);

    QPushButton *gamingSoloBtn = new QPushButton("Gaming Solo");
    gamingSoloBtn->setStyleSheet(getButtonStyle("#9E9E9E"));
    studyLayout->addWidget(gamingSoloBtn);

    QPushButton *gamingTogetherBtn = new QPushButton("Gaming Together");
    gamingTogetherBtn->setStyleSheet(getButtonStyle("#9E9E9E"));
    studyLayout->addWidget(gamingTogetherBtn);
    
    studyGroup->setLayout(studyLayout);
    mainLayout->addWidget(studyGroup);

    // ========== ATTENDANCE SECTION ==========
    QGroupBox *attendanceGroup = new QGroupBox("🎓 Classes");
    attendanceGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 12px; }");
    QHBoxLayout *attendanceLayout = new QHBoxLayout;
    
    QPushButton *lectureBtn = new QPushButton("Lecture");
    lectureBtn->setStyleSheet(getButtonStyle("#2196F3"));
    attendanceLayout->addWidget(lectureBtn);
    
    QPushButton *tutorialBtn = new QPushButton("Tutorial");
    tutorialBtn->setStyleSheet(getButtonStyle("#2196F3"));
    attendanceLayout->addWidget(tutorialBtn);
    
    attendanceGroup->setLayout(attendanceLayout);
    mainLayout->addWidget(attendanceGroup);

    // ========== HEALTH & WELLNESS SECTION ==========
    QGroupBox *healthGroup = new QGroupBox("💪 Health & Wellness");
    healthGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 12px; }");
    QHBoxLayout *healthLayout = new QHBoxLayout;
    
    QPushButton *waterBtn = new QPushButton("Water (Campus)");
    waterBtn->setStyleSheet(getButtonStyle("#00BCD4"));
    healthLayout->addWidget(waterBtn);
    
    QPushButton *waterDormBtn = new QPushButton("Water (Dorm)");
    waterDormBtn->setStyleSheet(getButtonStyle("#00BCD4"));
    healthLayout->addWidget(waterDormBtn);
    
    QPushButton *gymBtn = new QPushButton("Gym");
    gymBtn->setStyleSheet(getButtonStyle("#FF9800"));
    healthLayout->addWidget(gymBtn);
    
    QPushButton *readingBtn = new QPushButton("Reading");
    readingBtn->setStyleSheet(getButtonStyle("#00BCD4"));
    healthLayout->addWidget(readingBtn);
    
    healthGroup->setLayout(healthLayout);
    mainLayout->addWidget(healthGroup);

    // ========== SLEEP SECTION ==========
    QGroupBox *sleepGroup = new QGroupBox("😴 Sleep Schedule");
    sleepGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 12px; }");
    QHBoxLayout *sleepLayout = new QHBoxLayout;
    
    QPushButton *bedBtn = new QPushButton("Bed Time");
    bedBtn->setStyleSheet(getButtonStyle("#9C27B0"));
    sleepLayout->addWidget(bedBtn);
    
    QPushButton *wakeBtn = new QPushButton("Wake Time");
    wakeBtn->setStyleSheet(getButtonStyle("#9C27B0"));
    sleepLayout->addWidget(wakeBtn);
    
    sleepGroup->setLayout(sleepLayout);
    mainLayout->addWidget(sleepGroup);

    // ========== OTHER SECTION ==========
    QGroupBox *otherGroup = new QGroupBox("⭐ Other");
    otherGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 12px; }");
    QHBoxLayout *otherLayout = new QHBoxLayout;
    
    QPushButton *oneBtn = new QPushButton("One-Time Event");
    oneBtn->setStyleSheet(getButtonStyle("#607D8B"));
    otherLayout->addWidget(oneBtn);
    
    otherGroup->setLayout(otherLayout);
    mainLayout->addWidget(otherGroup);

    // ========== ACTION SECTION ==========
    QHBoxLayout *actionLayout = new QHBoxLayout;
    actionLayout->addStretch();
    
    QPushButton *resetBtn = new QPushButton("🔄 Reset Day");
    resetBtn->setStyleSheet("QPushButton { background-color: #ffcccc; color: #d32f2f; border: none; "
                           "border-radius: 4px; padding: 8px; font-weight: bold; }"
                           "QPushButton:hover { background-color: #ffb3b3; }"
                           "QPushButton:pressed { background-color: #ff9999; }");
    actionLayout->addWidget(resetBtn);
    
    mainLayout->addLayout(actionLayout);

    // Connect all signals
    connect(deepBtn, &QPushButton::clicked, this, &MainWindow::logDeepStudy);
    connect(shallowBtn, &QPushButton::clicked, this, &MainWindow::logShallowStudy);
    connect(scrollBtn, &QPushButton::clicked, this, &MainWindow::logScrolling);
    connect(studyBtn, &QPushButton::clicked, this, &MainWindow::logStudy);
    connect(gamingSoloBtn, &QPushButton::clicked, this, &MainWindow::logGamingSolo);
    connect(gamingTogetherBtn, &QPushButton::clicked, this, &MainWindow::logGamingTogether);
    connect(lectureBtn, &QPushButton::clicked, this, &MainWindow::logLecture);
    connect(tutorialBtn, &QPushButton::clicked, this, &MainWindow::logTutorial);
    connect(waterBtn, &QPushButton::clicked, this, &MainWindow::logWater);
    connect(waterDormBtn, &QPushButton::clicked, this, &MainWindow::logWaterDorm);
    connect(gymBtn, &QPushButton::clicked, this, &MainWindow::logGym);
    connect(readingBtn, &QPushButton::clicked, this, &MainWindow::logReading);
    connect(bedBtn, &QPushButton::clicked, this, &MainWindow::logBed);
    connect(wakeBtn, &QPushButton::clicked, this, &MainWindow::logWake);
    connect(oneBtn, &QPushButton::clicked, this, &MainWindow::logOneTime);
    connect(resetBtn, &QPushButton::clicked, this, &MainWindow::resetDay);

    central->setLayout(mainLayout);
    setCentralWidget(central);

    refreshDashboard();
}

void MainWindow::refreshDashboard()
{
    Storage db("events.log");
    ScoreConfig cfg;

    auto events = db.load_all();
    auto today = today_date();

    auto result = compute_day(events, today, cfg);

    QString text;
    
    // Title
    text += "<b style='font-size: 16px; color: #2c3e50;'>Today's Progress</b><br>";
    text += "<hr style='border: none; border-top: 2px solid #ecf0f1; margin: 8px 0;'>";
    
    // Score section with styling
    QString scoreColor = "#4CAF50";  // Green
    if (result.score < 30) scoreColor = "#FF6B6B";  // Red
    else if (result.score < 60) scoreColor = "#FF9800";  // Orange
    else if (result.score < 80) scoreColor = "#FFC107";  // Yellow
    
    text += QString("<b style='color: %1; font-size: 18px;'>📊 Focus Score: %2</b><br>")
            .arg(scoreColor).arg(result.score, 0, 'f', 1);
    
    text += QString("<b style='color: #2196F3;'>💬 Verdict:</b> %1<br>").arg(QString::fromStdString(result.verdict));
    text += QString("<b style='color: #9C27B0;'>🔥 Momentum:</b> %1<br>").arg(result.daily_momentum);
    text += "<br>";
    
    // Study section
    if (result.study_minutes > 0) {
        text += QString("<b style='color: #4CAF50;'>🎯 Study Time:</b> %1 minutes<br>").arg(result.study_minutes);
    }
    
    // Scrolling warning
    if (result.scrolling_minutes > 0) {
        text += QString("<b style='color: #FF6B6B;'>⚠️ Scrolling Time:</b> %1 minutes<br>").arg(result.scrolling_minutes);
    }
    
    // Classes attended
    if (!result.lectures.empty()) {
        text += "<b style='color: #2196F3;'>🎓 Lectures:</b> ";
        for (size_t i = 0; i < result.lectures.size(); ++i) {
            if (i > 0) text += ", ";
            text += QString::fromStdString(result.lectures[i]);
        }
        text += "<br>";
    }
    
    if (!result.tutorials.empty()) {
        text += "<b style='color: #2196F3;'>📝 Tutorials:</b> ";
        for (size_t i = 0; i < result.tutorials.size(); ++i) {
            if (i > 0) text += ", ";
            text += QString::fromStdString(result.tutorials[i]);
        }
        text += "<br>";
    }
    
    text += "<br>";
    
    // Water intake
    if (result.water_campus_count > 0 || result.water_dorm_count > 0) {
        text += QString("<b style='color: #00BCD4;'>💧 Water Intake:</b> Campus: %1x, Dorm: %2x<br>")
                .arg(result.water_campus_count).arg(result.water_dorm_count);
    }
    
    // Gym sessions
    if (result.gym_sessions > 0) {
        text += QString("<b style='color: #FF9800;'>💪 Gym Sessions:</b> %1<br>").arg(result.gym_sessions);
    }
    
    // Sleep info
    if (result.has_bedtime) {
        QString bedQuality = result.bedtime_after_230 ? "⚠️ Late" : "✓ Good";
        text += QString("<b style='color: #9C27B0;'>😴 Sleep: %1</b><br>").arg(bedQuality);
    }
    
    text += "<br>";
    
    // Motivational message
    QString motivation;
    if (result.score >= 80) {
        motivation = "🌟 Amazing day! Keep this momentum going!";
    } else if (result.score >= 60) {
        motivation = "👏 Good progress! You're on the right track.";
    } else if (result.score >= 40) {
        motivation = "💪 Keep pushing! Every action counts.";
    } else {
        motivation = "🚀 Time to turn it around! You got this!";
    }
    
    text += QString("<b style='color: #9C27B0; font-style: italic;'>%1</b>").arg(motivation);

    dashboardLabel->setText(text);
}

void MainWindow::logDeepStudy()
{
    bool ok;
    int minutes = QInputDialog::getInt(this, "Deep Study",
                                       "Minutes:", 60, 1, 600, 1, &ok);
    if (!ok) return;

    struct event e;
    e.type = eventType::deep_study;
    e.timestamp = now_timestamp();
    e.minutes = minutes;

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logShallowStudy()
{
    bool ok;
    int minutes = QInputDialog::getInt(this, "Shallow Study",
                                       "Minutes:", 30, 1, 600, 1, &ok);
    if (!ok) return;

    struct event e;
    e.type = eventType::shallow_study;
    e.timestamp = now_timestamp();
    e.minutes = minutes;

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logScrolling()
{
    bool ok;
    int minutes = QInputDialog::getInt(this, "Scrolling",
                                       "Minutes:", 30, 1, 600, 1, &ok);
    if (!ok) return;

    struct event e;
    e.type = eventType::scrolling;
    e.timestamp = now_timestamp();
    e.minutes = minutes;

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logStudy()
{
    bool ok;
    int minutes = QInputDialog::getInt(this, "Study",
                                       "Minutes:", 60, 1, 600, 1, &ok);
    if (!ok) return;

    struct event e;
    e.type = eventType::study;
    e.timestamp = now_timestamp();
    e.minutes = minutes;

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logGamingSolo()
{
    bool ok;
    int minutes = QInputDialog::getInt(this, "Gaming (Solo)",
                                       "Minutes:", 30, 1, 600, 1, &ok);
    if (!ok) return;

    struct event e;
    e.type = eventType::gaming_solo;
    e.timestamp = now_timestamp();
    e.minutes = minutes;

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logGamingTogether()
{
    bool ok;
    int minutes = QInputDialog::getInt(this, "Gaming (Together)",
                                       "Minutes:", 30, 1, 600, 1, &ok);
    if (!ok) return;

    struct event e;
    e.type = eventType::gaming_together;
    e.timestamp = now_timestamp();
    e.minutes = minutes;

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logReading()
{
    bool ok;
    int minutes = QInputDialog::getInt(this, "Reading",
                                       "Minutes:", 30, 1, 600, 1, &ok);
    if (!ok) return;

    struct event e;
    e.type = eventType::reading;
    e.timestamp = now_timestamp();
    e.minutes = minutes;

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logWater()
{
    bool ok;
    int ml = QInputDialog::getInt(this, "Water",
                                  "ml:", 500, 100, 3000, 100, &ok);
    if (!ok) return;

    struct event e;
    e.type = eventType::water_campus;
    e.timestamp = now_timestamp();
    e.ml = ml;

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logWaterDorm()
{
    bool ok;
    int ml = QInputDialog::getInt(this, "Water Dorm",
                                  "ml:", 6000, 100, 10000, 100, &ok);
    if (!ok) return;

    struct event e;
    e.type = eventType::water_dorm;
    e.timestamp = now_timestamp();
    e.ml = ml;

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logLecture()
{
    bool ok;
    QString course = QInputDialog::getText(this, "Lecture",
                                           "Course code:", QLineEdit::Normal, "", &ok);
    if (!ok || course.isEmpty()) return;

    struct event e;
    e.type = eventType::lecture;
    e.timestamp = now_timestamp();
    e.course = course.toStdString();

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logTutorial()
{
    bool ok;
    QString course = QInputDialog::getText(this, "Tutorial",
                                           "Course code:", QLineEdit::Normal, "", &ok);
    if (!ok || course.isEmpty()) return;

    struct event e;
    e.type = eventType::tutorial;
    e.timestamp = now_timestamp();
    e.course = course.toStdString();

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logGym()
{
    struct event e;
    e.type = eventType::gym;
    e.timestamp = now_timestamp();

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logBed()
{
    bool ok;
    QString timeStr = QInputDialog::getText(this, "Bed Time",
                                            "Time (HH:MM):", QLineEdit::Normal, "", &ok);
    if (!ok || timeStr.isEmpty()) return;

    // Parse HH:MM format
    auto parts = timeStr.split(':');
    if (parts.size() != 2) {
        QMessageBox::warning(this, "Error", "Invalid format. Use HH:MM");
        return;
    }

    bool hour_ok = false, min_ok = false;
    int hour = parts[0].toInt(&hour_ok);
    int minute = parts[1].toInt(&min_ok);

    if (!hour_ok || !min_ok || hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        QMessageBox::warning(this, "Error", "Invalid time. Use HH:MM (00-23 hours, 00-59 minutes)");
        return;
    }

    // Create timestamp for today with the specified time
    std::string today = today_date();
    std::string timestamp = today + " " + (hour < 10 ? "0" : "") + std::to_string(hour) + ":" +
                           (minute < 10 ? "0" : "") + std::to_string(minute);

    struct event e;
    e.type = eventType::bed_in;
    e.timestamp = timestamp;

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logWake()
{
    bool ok;
    QString timeStr = QInputDialog::getText(this, "Wake Time",
                                            "Time (HH:MM):", QLineEdit::Normal, "", &ok);
    if (!ok || timeStr.isEmpty()) return;

    // Parse HH:MM format
    auto parts = timeStr.split(':');
    if (parts.size() != 2) {
        QMessageBox::warning(this, "Error", "Invalid format. Use HH:MM");
        return;
    }

    bool hour_ok = false, min_ok = false;
    int hour = parts[0].toInt(&hour_ok);
    int minute = parts[1].toInt(&min_ok);

    if (!hour_ok || !min_ok || hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        QMessageBox::warning(this, "Error", "Invalid time. Use HH:MM (00-23 hours, 00-59 minutes)");
        return;
    }

    // Create timestamp for today with the specified time
    std::string today = today_date();
    std::string timestamp = today + " " + (hour < 10 ? "0" : "") + std::to_string(hour) + ":" +
                           (minute < 10 ? "0" : "") + std::to_string(minute);

    struct event e;
    e.type = eventType::wake;
    e.timestamp = timestamp;

    Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::logOneTime()
{
    bool ok;
    QString id = QInputDialog::getText(this, "One-Time ID",
                                       "Unique ID:", QLineEdit::Normal, "", &ok);
    if (!ok) return;

    double amount = QInputDialog::getDouble(this, "Amount",
                                            "Score delta:", 10.0, -100, 100, 1, &ok);
    if (!ok) return;

    QString name = QInputDialog::getText(this, "Name",
                                         "Event name:", QLineEdit::Normal, "", &ok);
    if (!ok) return;

    QString justification = QInputDialog::getText(this, "Justification",
                                                  "Why?", QLineEdit::Normal, "", &ok);
    if (!ok) return;

    struct event e;
    e.type = eventType::one_time;
    e.timestamp = now_timestamp();
    e.one_time_id = id.toStdString();
    e.one_time_name = name.toStdString();
    e.one_time_amount = amount;
    e.justification = justification.toStdString();

        // Prevent duplicate one-time IDs from the GUI as well
        auto existing = Storage("events.log").load_all();
        for (const auto& ev : existing) {
            if (ev.type == eventType::one_time && ev.one_time_id == e.one_time_id) {
                QMessageBox::warning(this, "Duplicate ID",
                                                         "A one-time event with this ID already exists.");
                return;
            }
        }

        Storage("events.log").append(e);
    refreshDashboard();
}

void MainWindow::resetDay()
{
    int ret = QInputDialog::getInt(this, "Reset Day",
                                   "Confirm reset (type 1):", 0, 0, 1, 1);
    if (ret != 1) return;

    Storage("events.log").remove_date(today_date());
    refreshDashboard();
}


