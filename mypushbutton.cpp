#include "mypushbutton.h"
#include<QPropertyAnimation>
#include<QString>
#include<QPixmap>
#include<QDebug>

MyPushButton::MyPushButton(QString normalImage,QString pressImage)
{
    this->normalImagePath = normalImage;  //按下前图片路径
    this->pressImagePath = pressImage;  //按下后图片路径

    QPixmap pix;
    bool FeedBack = pix.load(normalImage);
    if(!FeedBack)
    {
        qDebug() << "图片加载失败";
        return;
    }
    //设置按钮图片大小
    this->setFixedSize(pix.width(),pix.height());
    //设置不规则图片的样式
    this->setStyleSheet("QPushButton{border:0px;}");
    this->setFocusPolicy(Qt::NoFocus);
    //设置图标
    this->setIcon(pix);
    //设置图标大小
    this->setIconSize(QSize(pix.width(),pix.height()));

}
void MyPushButton::zoom1() //弹下
{
    //创建动画的对象
    QPropertyAnimation * animation = new QPropertyAnimation(this,"geometry");
    //设置动画的时间间隔
    animation->setDuration(200);
    //起始位置
    animation->setStartValue(QRect(this->x(),this->y(),this->width(),this->height()));
    //结束位置
    animation->setEndValue(QRect(this->x(),this->y()+15,this->width(),this->height()));
    //设置弹跳曲线
    animation->setEasingCurve(QEasingCurve::OutBounce);
    //开始执行动画
    animation->start();
}
void MyPushButton::zoom2()  //弹起
{
    //创建动画对象
    QPropertyAnimation * animation = new QPropertyAnimation(this,"geometry");
    //设置动画的时间间隔
    animation->setDuration(200);
    //设置开始位置
    animation->setStartValue(QRect(this->x(),this->y()+15,this->width(),this->height()));
    //设置结束位置
    animation->setEndValue(QRect(this->x(),this->y(),this->width(),this->height()));
    //设置弹跳曲线
    animation->setEasingCurve(QEasingCurve::OutBounce);
    //开始
    animation->start();
}
void MyPushButton::mousePressEvent(QMouseEvent *e)  //按下
{
    if(this->pressImagePath != " ")  //传入的按下图片不为空说明需要切换图片
    {
        QPixmap pix;
        bool FeedBack = pix.load(this->pressImagePath);
        if(!FeedBack)
        {
            qDebug() << "图片加载失败";
            return;
        }
        //设置按钮图片大小
        this->setFixedSize(pix.width(),pix.height());
        //设置不规则图片的样式
        this->setStyleSheet("QPushButton{border:0px;}");
        this->setFocusPolicy(Qt::NoFocus);
        //设置图标
        this->setIcon(pix);
        //设置图标大小
        this->setIconSize(QSize(250,76));
    }
    //让父类执行其他的内容
    return QPushButton::mousePressEvent(e);
}
void MyPushButton::mouseReleaseEvent(QMouseEvent *e)  //释放
{
    if(this->pressImagePath != " ")  //传入的按下图片不为空说明需要切换为初始图片
    {
        QPixmap pix;
        bool FeedBack = pix.load(this->normalImagePath);
        if(!FeedBack)
        {
            qDebug() << "图片加载失败";
            return;
        }
        //设置按钮图片大小
        this->setFixedSize(pix.width(),pix.height());
        //设置不规则图片的样式
        this->setStyleSheet("QPushButton{border:0px;}");
        this->setFocusPolicy(Qt::NoFocus);
        //设置图标
        this->setIcon(pix);
        //设置图标大小
        this->setIconSize(QSize(pix.width(),pix.height()));
    }
    //让父类执行其他的内容
    return QPushButton::mouseReleaseEvent(e);
}
