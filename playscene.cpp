#include "playscene.h"
#include"ConfigurationFile.h"
#include "mypushbutton.h"
#include"harrypotter.h"
#include<QPropertyAnimation>
#include<QMessageBox>
#include<QMouseEvent>
#include<QMenuBar>
#include<QPainter>
#include<QLabel>
#include<QDebug>
#include<QTimer>
#include<QTime>

PlayScene::PlayScene(int level)
{
    //打印进入哪一关
    QString str = QString("进入第 %1 关").arg(level);
    qDebug() << str;
    this->LevelIndex = level;
    for(int i = 0; i < M_BludgerNum; i++)
    {
        m_bludgers[i].level(level);
    }
    //初始化游戏场景
    //设置固定值大小
    this->setFixedSize(M_Width,M_Height);
    //设置图标
    this->setWindowIcon(QIcon(M_Icon));
    //设置标题
    this->setWindowTitle(M_Title);
    //定时器的初始化
    m_Timer.setInterval(M_Rate);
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
    //选择关卡难易程度传入相应的金色飞贼变换时间间隔
    m_goldenball.g_Switch = data.mData[LevelIndex];
    //启动游戏
    playGame();
}
//启动游戏
void PlayScene::playGame()
{
    //启动定时器
    m_Timer.start();
    //监听定时器发送的信号
    connect(&m_Timer,&QTimer::timeout,[=](){
        //更新界面
        updatePosition();
        //更新绘制
        update();
        //碰撞检测
        collisionDetection();
    });
}
//更新元素位置
void PlayScene::updatePosition()
{
    //发射游走球
    shoot();
    //计算所有非空闲游走球的当前坐标
    for(int i = 0; i < M_BludgerNum; i++)
    {
        //如果非空闲，计算发射的位置
        if(m_bludgers[i].m_Free == false)
        {
            m_bludgers[i].updatePosition();
        }
    }
    //更新金色飞贼的位置
    changePosition();
}
//绘制背景
void PlayScene::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    QPixmap pix;
    pix.load(M_PlayScene);
    painter.drawPixmap(0,0,this->width(),this->height(),pix);
    //绘制玩家角色
    painter.drawPixmap(HP.m_X,HP.m_Y,HP.M_HP);
    //绘制游走球
    for(int i = 0; i < M_BludgerNum; i++)
    {
        //如果非空闲要绘制
        if(m_bludgers[i].m_Free == false)
        {
            painter.drawPixmap(m_bludgers[i].m_X,int(m_bludgers[i].m_Y),m_bludgers[i].m_Bludger);
        }
    }
    painter.drawPixmap(m_goldenball.m_X,m_goldenball.m_Y,m_goldenball.m_GoldenBall);
}
//重写鼠标移动事件来控制玩家角色的移动
void PlayScene::mouseMoveEvent(QMouseEvent *event)
{
    //鼠标设置在图片中间
    int x = event->x() - HP.m_Rect.width() / 2;
    int y = event->y() - HP.m_Rect.height() / 2;
    //边界检测
    if(x < 0)
    {
        x = 0;
    }
    if(x > M_Width - HP.m_Rect.width())
    {
        x = M_Width - HP.m_Rect.width();
    }
    if(y < 0)
    {
        y = 0;
    }
    if(y > M_Height - HP.m_Rect.height())
    {
        y = M_Height - HP.m_Rect.height();
    }
    HP.setPosition(x,y);
}
//游走球发射函数
void PlayScene::shoot()
{
    if(HP.m_Y == M_Height - HP.m_Rect.height())
    {
        return;
    }
    //累加时间间隔记录
    b_recorder++;
    //记录数字未达到发射子弹的时间间隔时直接返回
    if(b_recorder < M_BludgerTime)
    {
        return;
    }
    //发射子弹
    for(int i = 0; i < M_BludgerNum; i++)
    {
        //如果游走球处于空闲状态就发射
        if(m_bludgers[i].m_Free)
        {
            //将空闲状态置为假
            m_bludgers[i].m_Free = false;
            //设置发射坐标
            m_bludgers[i].m_X = HP.m_X;
            m_bludgers[i].m_Y = 0;
            break;
        }
    }
    //记录清零
    b_recorder = 0;
}
//金色飞贼位置变换函数
void PlayScene::changePosition()
{
    if(HP.m_Y == M_Height - HP.m_Rect.height())
    {
        return;
    }
    g_recorder++;
    //未达到就直接返回
    if(g_recorder < m_goldenball.g_Switch)
    {
        return;
    }
    //随机种子
    QTime time = QTime::currentTime();
    qsrand(time.msec() + time.second() * 1000);
    m_goldenball.m_X = qrand() % 1600;
    m_goldenball.m_Y = qrand() % (800 - 40) + 40;
    m_goldenball.m_Rect.moveTo(m_goldenball.m_X,m_goldenball.m_Y);
    //记录清零
    g_recorder = 0;
}

void PlayScene::collisionDetection()
{
    //遍历所有非空闲状态的游走球
    for(int i = 0; i < M_BludgerNum; i++)
    {
        //若游走球空闲就执行下一循环
        if(m_bludgers[i].m_Free)
        {
            continue;
        }
        //如果游走球和玩家相交则碰撞则玩家失败
        if(m_bludgers[i].m_Rect.intersects(HP.m_Rect1))
        {
           //失败信息弹窗弹出
           failBox->information(this,"提示","游戏失败，再接再厉！点击OK返回");
           //定时器停止
           //m_Timer.stop();
           //本界面隐藏
           this->hide();
           //发出返回信号
           emit chooseSceneBack();
           break;
           //m_Timer.start();
        }
    }
    //检测是否找到金色飞贼
    if(m_goldenball.m_Rect.intersects(HP.m_Rect2))
    {
        winBox->information(this,"提示","恭喜玩家游戏胜利！点击OK返回");
        //m_Timer.stop();
        this->hide();
        emit chooseSceneBack();
        //m_Timer.start();
    }
}



