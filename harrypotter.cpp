#include "harrypotter.h"
#include "ConfigurationFile.h"

HarryPotter::HarryPotter()
{
    //初始化加载玩家角色的图片资源
    M_HP.load(M_Player);
    //初始化玩家的初始坐标
    m_X = (M_Width - M_HP.width()) / 2;
    m_Y = M_Height - M_HP.height();
    //初始化矩形边框
    //用于防止移除界面的边框
    m_Rect.setWidth(M_HP.width());
    m_Rect.setHeight(M_HP.height());
    m_Rect.moveTo(m_X,m_Y);
    //用于检测碰撞的边框
    m_Rect1.setWidth(60);
    m_Rect1.setHeight(60);
    m_Rect1.moveTo(m_X,m_Y);
    m_Rect2.setWidth(20);
    m_Rect2.setHeight(20);
    m_Rect2.moveTo(m_X, m_Y);
}

void HarryPotter::setPosition(int x, int y)
{
    m_X = x;
    m_Y = y;
    m_Rect.moveTo(m_X,m_Y);
    m_Rect1.moveTo(m_X + 120,m_Y + 50);
    m_Rect2.moveTo(m_X + 10, m_Y);
}
