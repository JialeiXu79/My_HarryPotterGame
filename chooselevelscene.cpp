#include "chooselevelscene.h"
#include"ConfigurationFile.h"
#include"mypushbutton.h"
#include<QMenuBar>
#include<QPainter>
#include<QPixmap>
#include<QDebug>
#include<QTimer>
#include<QLabel>

ChooseLevelScene::ChooseLevelScene(QWidget *parent)
{
    /////////////////配置选择关卡的场景/////////////////
    //设置固定大小
    this->setFixedSize(M_Width,M_Height);
    //设置图标
    this->setWindowIcon(QIcon(M_Icon));
    //设置标题
    this->setWindowTitle("选择关卡");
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
    BackButton->move(this->width()-BackButton->width()+10,this->height()-BackButton->height()-22);
    //点击返回
    connect(BackButton,&MyPushButton::clicked,[=](){
        //告诉主场景用户点击了返回 主场景需要监听ChooseLevel的返回按钮
        //延时返回
        QTimer::singleShot(500,this,[=](){
           emit this->chooseSceneBack();
        });
    });

    //创建选择关卡的按钮
    for(int i =0; i < 9; i++)
    {
        MyPushButton * MenuButton = new MyPushButton(M_LevelButton);
        MenuButton->setParent(this);
        MenuButton->move(420 + i % 3 * 400, 250 + i / 3 * 200);
        //监听每个按钮的点击事件
        connect(MenuButton,&MyPushButton::clicked,[=](){
            //选择关卡进入相应的游戏场景
            this->hide();  //隐藏选择关卡的场景
            PlayScene * play = NULL;
            play = new PlayScene(i + 1);  //创建游戏场景
            play->show();  //显示游戏场景
            connect(play,&PlayScene::chooseSceneBack,[=](){
               this->show();
               delete play;
            });
        });
        //按钮上的文字
        QLabel * label = new QLabel;
        label->setParent(this);
        label->setStyleSheet("color:white");
        QFont font;
        font.setPointSize(14);  //字体大小
        label->setFont(font);
        label->setFixedSize(MenuButton->width(),MenuButton->height());
        label->setTextFormat(Qt::RichText);
        label->setText( QString::number(i + 1));
        label->move(420 + i % 3 * 400, 250 + i / 3 * 200);
        //设置label上的对齐方式
        label->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);  //水平居中和垂直居中
        //Label覆盖了Button 需要让鼠标穿透Label传给按钮
        label->setAttribute(Qt::WA_TransparentForMouseEvents);
    }

}
//绘制图片
void ChooseLevelScene::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    //设置背景
    QPixmap pix;
    pix.load(M_BackGround);
    painter.drawPixmap(0,0,this->width(),this->height(),pix);
    pix.load(M_TitleIcon);  //背景标题
    painter.drawPixmap((this->width()-pix.width())*0.5,70,pix.width(),pix.height(),pix);
}
