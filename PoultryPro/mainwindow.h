#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidgetItem>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// --- مفهوم التجريد (Abstraction) ---
class FarmAsset {
public:
    virtual double getCost() = 0; // دالة افتراضية نقية (تعدد الأشكال)
    virtual ~FarmAsset() {}
};

// --- مفهوم الوراثة (Inheritance) ---
class VaccinationRecord : public FarmAsset {
private:
    double cost; // الكبسلة (Encapsulation)
public:
    VaccinationRecord(double c) : cost(c) {}
    double getCost() override { return cost; }
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // ربط الأزرار بناءً على تصميمك
    void on_btn_start_cycle_clicked();    // صفحة 1
    void on_btn_feed_next_clicked();     // صفحة 2
    void on_btn_next_day_clicked();      // صفحة 3 (التحكم)
    void on_btn_add_vaccine_clicked();   // صفحة 4 (التحصينات)
    void on_btn_finish_cycle_clicked();  // صفحة 5 (التقرير)

private:
    Ui::MainWindow *ui;

    // كبسلة البيانات الحساسة (Encapsulation)
    double farmRent = 0;
    double chickPrice = 0;
    int initialChicks = 0;
    double operatingCosts = 0;
    double feedCosts = 0;

    int totalDead = 0;
    int currentDay = 1;
    double vaccineTotal = 0;
};
#endif