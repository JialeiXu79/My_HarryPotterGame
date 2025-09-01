#include "final.h"
#include"ConfigurationFile.h"
#include"mypushbutton.h"
#include<QTimer>
#include<QMenuBar>
#include<QPainter>
#include<QDebug>

Final::Final()
{
    //初始化游戏场景
    //设置固定值大小
    this->setFixedSize(M_Width,M_Height);
    //设置图标
    this->setWindowIcon(QIcon(M_Icon));
    //设置标题
    this->setWindowTitle(M_Title);
    //创建菜单栏
    QMenuBar * bar = menuBar();
    setMenuBar(bar);
    //创建开始菜单
    QMenu * StartMenu = bar->addMenu("开始");
    //创建退出的菜单项
    QAction * QuitAction = StartMenu->addAction("退出");
    //点击退出按钮实现退出游戏
    connect(QuitAction,&QAction::triggered,[=](){
        this->close();
    });
    //返回按钮
    MyPushButton * BackButton = new MyPushButton(M_BackButton,M_BackSelectButton);
    BackButton->setParent(this);
    BackButton->move(this->width()-BackButton->width(),this->height()-BackButton->height()-15);
    //点击返回
    connect(BackButton,&MyPushButton::clicked,[=](){
        //告诉主场景用户点击了返回 主场景需要监听PlayScene的返回按钮
        //延时返回
        qDebug() << "点击了游戏场景的按钮";
        QTimer::singleShot(500,this,[=](){
           emit this->chooseSceneBack();
        });
    });
}
void Final::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    QPixmap pix;
    pix.load(M_PlayScene);
    painter.drawPixmap(0,0,this->width(),this->height(),pix);
}
