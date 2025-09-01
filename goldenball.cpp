#include "goldenball.h"
#include<QTime>

GoldenBall::GoldenBall()
{
    //加载资源
    m_GoldenBall.load(M_GoldenBall);
    //金色飞贼的坐标
    qsrand(QTime(0,0,0).secsTo(QTime::currentTime()));
    m_X = qrand() % 1600;
    m_Y = qrand() % (800 - 40) + 40;
    //初始化金色飞贼位置变换的时间间隔
    g_Switch = M_GoldenSwitch;
    //金色飞贼的边框
    m_Rect.setWidth(50);
    m_Rect.setHeight(m_GoldenBall.height());
    m_Rect.moveTo(m_X, m_Y);
}
