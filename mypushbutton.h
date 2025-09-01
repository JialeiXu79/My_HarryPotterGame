#ifndef MYPUSHBUTTON_H
#define MYPUSHBUTTON_H
#include <QPushButton>

class MyPushButton : public QPushButton
{
    Q_OBJECT
public:

    //自定义构造函数 参数一 正常情况下显示的按钮图片路径 参数二 按下后显示的按钮图片路径
    MyPushButton(QString normalImage,QString pressImage = " ");
    //成员属性 保存正常情况下按钮的路径
    QString normalImagePath;
    //按下后的图片路径
    QString pressImagePath;
    //弹跳特效函数
    void zoom1();  //向下
    void zoom2();  //向上
    //重写鼠标的按下和释放事件
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);


signals:

public slots:
};

#endif // MYPUSHBUTTON_H
