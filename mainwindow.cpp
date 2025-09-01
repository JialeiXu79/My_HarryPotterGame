#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "ConfigurationFile.h"
#include "mypushbutton.h"
#include"harrypotter.h"
#include<QPainter>
#include<QTimer>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ////////////////////////配置主场景/////////////////////////
    //设置固定大小
    setFixedSize(M_Width,M_Height);
    //设置图标
    setWindowIcon(QIcon(M_Icon));
    //设置标题
    setWindowTitle(M_Title);
    //退出按钮实现
    connect(ui->actionquit,&QAction::triggered,[=](){
        this->close();
    });
    //开始游戏的按钮
    MyPushButton * startButton = new MyPushButton(M_StartButton);
    startButton->setParent(this);
    startButton->move((this->width()-startButton->width())/2,this->height() * 0.65);
    //指针指向一个选择关卡的场景
    chooseLevel = new ChooseLevelScene;
    //监听选择关卡场景的返回按钮的信号
    connect(chooseLevel,&ChooseLevelScene::chooseSceneBack,this,[=](){
        chooseLevel->hide();  //选择关卡场景隐藏
        this->show();  //重新显示主场景
    });
    //点击按钮有弹起的特效
    connect(startButton,&MyPushButton::clicked,[=](){
        //弹起特效
        startButton->zoom1();
        startButton->zoom2();
        //延时进入到选择关卡的场景  延时0.5秒后在进入到关卡选择的场景
        QTimer::singleShot(500,this,[=](){
            //原场景隐藏
            this->hide();
            //显示选择关卡的场景
            chooseLevel->show();
        });
    });
}
//画家绘制背景图
void MainWindow::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    QPixmap pix;
    pix.load(M_BackGround);
    painter.drawPixmap(0,0,pix);
    pix.load(M_MainTitle);
    painter.drawPixmap((this->width()-pix.width())*0.5,200,pix.width(),pix.height(),pix);
}

MainWindow::~MainWindow()
{
    delete ui;
}

