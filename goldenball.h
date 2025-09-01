#ifndef GOLDENBALL_H
#define GOLDENBALL_H
#include "ConfigurationFile.h"
#include<QPixmap>
#include<QRect>
#include<QTime>

class GoldenBall
{
public:
    //构造函数
    GoldenBall();
    QPixmap m_GoldenBall;
    //金色飞贼坐标坐标
    int m_X;
    int m_Y;
    //金色飞贼位置变换时间间隔移动速度
    int g_Switch;
    //金色飞贼的矩形边框，用于检测是否被找到
    QRect m_Rect;
};

#endif // GOLDENBALL_H
