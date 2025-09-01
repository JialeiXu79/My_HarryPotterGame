#include "levelData.h"
#include"ConfigurationFile.h"

LevelScene::LevelScene(QObject *parent) : QObject(parent)
{
    //第一关
    int speed1 = M_GoldenSwitch;
    mData.insert(1,speed1);
    //第二关
    int speed2 = M_GoldenSwitch - 50;
    mData.insert(2,speed2);
    //第三关
    int speed3 = M_GoldenSwitch - 100;
    mData.insert(3,speed3);
    //第四关
    int speed4 = M_GoldenSwitch - 150;
    mData.insert(4,speed4);
    //第五关
    int speed5 = M_GoldenSwitch - 200;
    mData.insert(5,speed5);
    //第六关
    int speed6 = M_GoldenSwitch - 250;
    mData.insert(6,speed6);
    //第七关
    int speed7 = M_GoldenSwitch - 300;
    mData.insert(7,speed7);
    //第八关
    int speed8 = M_GoldenSwitch - 350;
    mData.insert(8,speed8);
    //第九关
    int speed9 = M_GoldenSwitch - 400;
    mData.insert(9,speed9);
}
