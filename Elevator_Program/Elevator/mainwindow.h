#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "ECS.h"
#include "Passenger.h"

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_4_clicked();

    void on_pushButton_1_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_Up_clicked();

    void on_pushButton_Down_clicked();

    void on_pushButton_Help_clicked();

    void on_pushButton_Power_clicked();

    void on_pushButton_Fire_clicked();

    void on_pushButton_Open_clicked();

    void on_pushButton_Close_clicked();

    void on_checkBox_stateChanged(int arg1);

    void on_comboBox_activated(int index);

    void on_checkBox_Obstacle_stateChanged(int arg1);

private:
    Ui::MainWindow *ui;
    int globalindex;
};
#endif // MAINWINDOW_H
