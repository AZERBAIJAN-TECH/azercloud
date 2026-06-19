#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "api.h"

std::string clientID = Api::getClientID();

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    volumePopup = new QWidget(this);
    volumePopup->setWindowFlags(Qt::Popup | Qt::FramelessWindowHint);
    QSlider *volumeSlider = new QSlider(Qt::Vertical, volumePopup);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(50);
    volumeSlider->setFixedHeight(120);
    QVBoxLayout *layout = new QVBoxLayout(volumePopup);
    layout->setContentsMargins(5, 5, 5, 5);
    layout->addWidget(volumeSlider);
    volumePopup->setLayout(layout);
    volumePopup->adjustSize();

    ui->nameLineEdit->setFocusPolicy(Qt::NoFocus);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_volumeButton_clicked()
{
    if (!volumePopup) return;

    QPoint buttonPos = ui->volumeButton->mapToGlobal(QPoint(0, 0));

    int x = buttonPos.x() + (ui->volumeButton->width() - volumePopup->width()) / 2;
    int y = buttonPos.y() - volumePopup->height() - 5;

    volumePopup->move(x, y);
    volumePopup->show();
}


void MainWindow::on_songFindButton_clicked()
{
    ui->songLineEdit->clear();
}

