#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<iostream>


ECS myECS(2, 4);

Passenger Passenger1(myECS, 1);
Passenger Passenger2(myECS, 2);


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)

{
    ui->setupUi(this);
    globalindex = 0;
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_1_clicked()
{
    if (globalindex == 0){
        Passenger1.Press(1);
        return;
    }

    Passenger2.Press(1);
}


void MainWindow::on_pushButton_2_clicked()
{

    if (globalindex == 0){
        Passenger1.Press(2);
        return;
    }

    Passenger2.Press(2);
}


void MainWindow::on_pushButton_3_clicked()
{
    if (globalindex == 0){
        Passenger1.Press(3);
        return;
    }

    Passenger2.Press(3);
}


void MainWindow::on_pushButton_Up_clicked()
{
    if (globalindex == 0){
        Passenger1.Press(Passenger1.getFloor(), "up", Passenger1.getElevatorIndexForPassenger());
        return;
    }
    Passenger2.Press(Passenger2.getFloor(), "up", Passenger2.getElevatorIndexForPassenger());
}


void MainWindow::on_pushButton_Down_clicked()
{
    if (globalindex == 0){
        Passenger1.Press(Passenger1.getFloor(), "down", Passenger1.getElevatorIndexForPassenger());
        return;
    }
    Passenger2.Press(Passenger2.getFloor(), "down", Passenger2.getElevatorIndexForPassenger());
}

void MainWindow::on_pushButton_4_clicked()
{
    if (globalindex == 0){
        Passenger1.Press(4);
        return;
    }

    Passenger2.Press(4);
}


void MainWindow::on_pushButton_Help_clicked()
{
    if (globalindex == 0){
        Passenger1.Press_Help();
        return;
    }

    Passenger2.Press_Help();
}


void MainWindow::on_pushButton_Power_clicked()
{
    if (globalindex == 0){
        Passenger1.getECS().ECS_Send_Signal("PowerOut", Passenger1.getElevatorIndexForPassenger());
        return;
    }

    Passenger2.getECS().ECS_Send_Signal("PowerOut", Passenger2.getElevatorIndexForPassenger());
}


void MainWindow::on_pushButton_Fire_clicked()
{
    if (globalindex == 0){
        Passenger1.getECS().ECS_Send_Signal("Fire", Passenger1.getElevatorIndexForPassenger());
        return;
    }

    Passenger2.getECS().ECS_Send_Signal("Fire", Passenger2.getElevatorIndexForPassenger());
}


void MainWindow::on_pushButton_Open_clicked()
{
    if (globalindex == 0){
        Passenger1.Press_Open();
        return;
    }

    Passenger2.Press_Open();
}


void MainWindow::on_pushButton_Close_clicked()
{
    if (globalindex == 0){
        Passenger1.Press_Close();
        return;
    }

    Passenger2.Press_Close();
}

void MainWindow::on_checkBox_stateChanged(int arg1)
{
    if (globalindex == 0){
        if (arg1 == 0){
             cout << "Console: Removing weight..." << endl;
             myECS.getElevator(Passenger1.getElevatorIndexForPassenger())->RemoveWeight(10000);
             return;
        }
        else{
            myECS.getElevator(Passenger1.getElevatorIndexForPassenger())->AddWeight(10000);
            return;
        }
     }

    if (arg1 == 0){
         cout << "Removing weight..." << endl;
         myECS.getElevator(Passenger2.getElevatorIndexForPassenger())->RemoveWeight(10000);
         return;
    }
    else{
        myECS.getElevator(Passenger2.getElevatorIndexForPassenger())->AddWeight(10000);
        return;
    }


}

void MainWindow::on_comboBox_activated(int index)
{
    cout << index << endl;
    globalindex = index;
}


void MainWindow::on_checkBox_Obstacle_stateChanged(int arg1)
{
    if (globalindex == 0){
        if (arg1 == 0){
        myECS.getElevator(Passenger1.getElevatorIndexForPassenger())->Close(false);
        return;
        }
        else{
            myECS.getElevator(Passenger1.getElevatorIndexForPassenger())->Close(true);
            return;
        }
    }

    if (arg1 == 0){
    myECS.getElevator(Passenger2.getElevatorIndexForPassenger())->Close(false);
    return;
    }

    else{
        myECS.getElevator(Passenger2.getElevatorIndexForPassenger())->Close(true);
        return;
    }

}

