#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include"chooselevelscene.h"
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
    //重写paintEvent事件画背景图
    void paintEvent(QPaintEvent *);
    //选择关卡场景的指针
    ChooseLevelScene * chooseLevel = NULL;

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
