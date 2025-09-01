#ifndef BLUDGER_H
#define BLUDGER_H
#include "ConfigurationFile.h"
#include<QPixmap>
#include<QRect>

class Bludger
{
public:
    Bludger();
    //更新游走球坐标
    void updatePosition();
    //游走球图片
    QPixmap m_Bludger;
    //游走球坐标
    int m_X;
    double m_Y;
    //游走球移动速度
    double b_Speed;
    //游走球是否闲置
    bool m_Free;
    //游走球的矩形边框，用于检测是否击打到玩家
    QRect m_Rect;
    int levelindex;
    void level(int level);
};

#endif // BLUDGER_H
