#include "ZShap.h"
#include <cstdlib>
#include "Utils.h"
#include "StaticShap.h"

Point ZShap::shapLib[2][4] = { //这种初始化方式是C++11语法
       {{0,0},{1,0},{0,-1},{-1,-1}},//正Z1	
       {{0,0},{1,-1},{0,1},{1,0}}//正Z2
	};

ZShap::ZShap()
{
    index = rand()%2;
    x = WIDTH/2;
    y = 2;
}

void ZShap::change()
{
    Point temp[4];
    int tempIndex = index==0?1:0;//先假设变形 Line只有两种形态
    makeShap(temp, tempIndex);
    if(StaticShap::getInstance()->collide(0, 0, temp))
    {
        return;
    }
    index = tempIndex;//完成变形
}

void ZShap::show()
{
    //画出图形
    for(int i = 0;i < 4;i++)
    {
        int lx = shapLib[index][i].x+x;
        int ly = shapLib[index][i].y+y;
        Utils::drawPoint(lx, ly);
    }
}

void ZShap::leftMove()
{
    Point temp[4];
    makeShap(temp, index);//根据图形的下标和当前位置构建一个图形数组
    if(StaticShap::getInstance()->collide(-1, 0, temp))
    {
        return;
    }
    x--;
}

void ZShap::rightMove()
{
    Point temp[4];
    makeShap(temp, index);//根据图形的下标和当前位置构建一个图形数组
    if(StaticShap::getInstance()->collide(1, 0, temp))
    {
        return;
    }
    x++;
}

bool ZShap::downMove()
{
    Point temp[4];
    makeShap(temp, index);//根据图形的下标和当前位置构建一个图形数组
    if(StaticShap::getInstance()->collide(0, 1, temp))
    {
        StaticShap::getInstance()->addToMap(temp);//加入静态图形
        StaticShap::getInstance()->clearLines();
        return true;
    }
    y++;
    return false;
}

void ZShap::makeShap(Point (&shapArr)[4], int shapI)
{
    for(int i = 0;i < 4;i++)
    {
        shapArr[i].x = shapLib[shapI][i].x+x;
        shapArr[i].y = shapLib[shapI][i].y+y;
    }
}
