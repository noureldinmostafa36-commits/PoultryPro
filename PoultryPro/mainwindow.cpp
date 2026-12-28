#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    ui->tabWidget->setCurrentIndex(0);

    // ضبط الجدول ليملأ المساحة
    ui->vaccineTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

MainWindow::~MainWindow() { delete ui; }

// 1. صفحة "إعداد المزرعة"
void MainWindow::on_btn_start_cycle_clicked() {
    farmRent = ui->input_farm_rent->value();
    chickPrice = ui->input_chick_price->value();
    initialChicks = ui->input_total_chicks->value();
    operatingCosts = ui->input_operating_costs->value();
    ui->tabWidget->setCurrentIndex(1);
}

// 2. صفحة "أسعار الأعلاف"
void MainWindow::on_btn_feed_next_clicked() {
    feedCosts = ui->input_feed_badi->value() + ui->input_feed_nami->value();
    ui->tabWidget->setCurrentIndex(2);
}

// 3. صفحة "لوحة التحكم"
void MainWindow::on_btn_next_day_clicked() {
    currentDay++;
    totalDead += (ui->sb_natural_mortality->value() + ui->sb_sick_mortality->value());

    ui->lbl_current_age->setText(QString::number(currentDay));
    ui->lbl_remaining_birds->setText(QString::number(initialChicks - totalDead));

    ui->sb_natural_mortality->setValue(0);
    ui->sb_sick_mortality->setValue(0);
}

// 4. صفحة "التحصينات"
void MainWindow::on_btn_add_vaccine_clicked() {
    int row = ui->vaccineTable->rowCount();
    ui->vaccineTable->insertRow(row);

    QString vDay = ui->sb_vac_day->text();
    QString vName = ui->txt_vac_name->text();
    double vCost = ui->sb_vac_cost->value();

    // حساب التكلفة
    vaccineTotal += vCost;

    ui->vaccineTable->setItem(row, 0, new QTableWidgetItem(vDay));
    ui->vaccineTable->setItem(row, 1, new QTableWidgetItem(vName));
    ui->vaccineTable->setItem(row, 2, new QTableWidgetItem("تم"));
    ui->vaccineTable->setItem(row, 3, new QTableWidgetItem(QString::number(vCost)));

    ui->txt_vac_name->clear();
    ui->sb_vac_cost->setValue(0.0);
}

// 5. صفحة "التقرير الختامي" - هنا الربط الكامل
void MainWindow::on_btn_finish_cycle_clicked() {
    // حساب التكاليف
    double totalChicksPurchase = initialChicks * chickPrice;
    double totalExpenses = farmRent + operatingCosts + totalChicksPurchase + feedCosts + vaccineTotal;

    // حساب الإيرادات (المبيعات)
    double totalWeight = ui->sb_final_weight->value();
    double marketPrice = ui->sb_market_price->value();
    double totalRevenue = totalWeight * marketPrice;

    // حساب صافي الربح
    double netProfit = totalRevenue - totalExpenses;

    // --- العرض على الشاشة في التقرير النهائي ---
    ui->lbl_total_revenue->setText(QString::number(totalRevenue) + " ج.م"); // عرض الإيرادات
    ui->lbl_total_costs->setText(QString::number(totalExpenses) + " ج.م");   // عرض المصاريف
    ui->lbl_total_vac_cost->setText(QString::number(vaccineTotal) + " ج.م"); // عرض التحصينات
    ui->lbl_total_dead_count->setText(QString::number(totalDead));         // عرض النافق
    ui->lbl_final_profit->setText(QString::number(netProfit) + " ج.م");      // عرض صافي الربح

    // تلوين الربح بالأخضر والخسارة بالأحمر
    if (netProfit >= 0) ui->lbl_final_profit->setStyleSheet("color: green; font-weight: bold;");
    else ui->lbl_final_profit->setStyleSheet("color: red; font-weight: bold;");

    ui->tabWidget->setCurrentIndex(4);
}