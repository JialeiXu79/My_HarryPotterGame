#include "bludger.h"
#include<QTime>

Bludger::Bludger()  //初始化相关属性
{
    //加载资源
    m_Bludger.load(M_Bludger);
    //游走球的坐标
    m_X = 0;
    m_Y = 0;
    //游走球的状态
    m_Free = true;  //默认空闲
    //游走球的默认速度
    b_Speed = M_BludgerSpeed;
    //游走球的边框
    m_Rect.setWidth(m_Bludger.width());
    m_Rect.setHeight(m_Bludger.height());
    m_Rect.moveTo(m_X,int(m_Y));
}
void Bludger::updatePosition()
{
    //空闲状态下的游走球不需要计算坐标直接返回
    if(m_Free)
    {
        return;
    }
    //非空闲状态下的游走球需要向下移动
    b_Speed += 0.1;
    m_Y += b_Speed;
    m_Rect.moveTo(m_X,int(m_Y));
    if(m_Y >= M_Height)//当游走球出了边框之后将其置为空闲状态
    {
        m_Free = true;
        b_Speed = M_BludgerSpeed + levelindex;
    }
}

void Bludger::level(int level)
{
    levelindex = level;
}
