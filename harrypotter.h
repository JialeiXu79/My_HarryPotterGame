#ifndef HARRYPOTTER_H
#define HARRYPOTTER_H
#include<QPixmap>
#include<QRect>

class HarryPotter
{
public:
    HarryPotter();
    //设置角色的位置
    void setPosition(int x, int y);
    //玩家角色对象
    QPixmap M_HP;
    //角色的坐标
    int m_X;
    int m_Y;
    //角色所在的矩形边框
    QRect m_Rect;
    QRect m_Rect1;
    QRect m_Rect2;
};

#endif // HARRYPOTTER_H
