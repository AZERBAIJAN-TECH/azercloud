#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
private slots:
    void on_volumeButton_clicked();

    void on_songFindButton_clicked();

private:
    Ui::MainWindow *ui;
    QWidget *volumePopup;
};
#endif // MAINWINDOW_H
