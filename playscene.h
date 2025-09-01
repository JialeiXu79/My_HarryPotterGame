#ifndef PLAYSCENE_H
#define PLAYSCENE_H
#include"chooselevelscene.h"
#include"harrypotter.h"
#include"bludger.h"
#include"goldenball.h"
#include"levelData.h"
#include<QMainWindow>
#include<QMessageBox>
#include<QTimer>
#include<QLabel>

class PlayScene : public QMainWindow
{
    Q_OBJECT
public:
    PlayScene(int level);  //游戏场景
    int LevelIndex;  //记录用户所选关卡
    //重写PaintEvent
    void paintEvent(QPaintEvent *);
    //定时器用于更新画面
    QTimer m_Timer;
    //创建玩家角色
    HarryPotter HP;
    //重写鼠标移动事件来控制玩家角色的移动
    void mouseMoveEvent(QMouseEvent *event);
    //更新画面
    void updatePosition();
    //启动游戏
    void playGame();
    //游走球对象数组
    Bludger m_bludgers[M_BludgerNum];
    //发射游走球间隔时间记录
    int b_recorder;
    //游走球发射函数
    void shoot();
    //金色飞贼对象
    GoldenBall m_goldenball;
    //金色飞贼变换时间记录
    int g_recorder;
    //金色飞贼位置变换函数
    void changePosition();
    //关卡难易数据对象
    LevelScene data;
    //碰撞检测函数
    void collisionDetection();
    //选择关卡界面
    //结束弹窗
    QMessageBox * winBox = new QMessageBox();
    QMessageBox * failBox = new QMessageBox();

signals:
    //告诉主场景返回的信号
    void chooseSceneBack();

public slots:
};

#endif // PLAYSCENE_H
