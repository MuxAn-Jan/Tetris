#include "RLShap.h"
#include <cstdlib>
#include "Utils.h"
#include "StaticShap.h"

Point RLShap::shapLib[4][4] = { //这种初始化方式是C++11语法
        {{0,0},{-1,0},{0,-1},{0,-2}},//反L1	
        {{0,0},{0,-1},{1,0},{2,0}},//反L2	
        {{0,0},{1,0},{0,1},{0,2}},//反L3	
        {{0,0},{-1,0},{-2,0},{0,1}}//反L4
	};

RLShap::RLShap()
{
    index = rand()%4;
    x = WIDTH/2;
    y = 2;
}

void RLShap::change()
{
    Point temp[4];
    int tempIndex = index==3?0:index+1;
    makeShap(temp, tempIndex);
    if(StaticShap::getInstance()->collide(0, 0, temp))
    {
        return;
    }
    index = tempIndex;
}

void RLShap::show()
{
    //画出图形
    for(int i = 0;i < 4;i++)
    {
        int lx = shapLib[index][i].x+x;
        int ly = shapLib[index][i].y+y;
        Utils::drawPoint(lx, ly);
    }
}

void RLShap::leftMove()
{
    Point temp[4];
    makeShap(temp, index);//根据图形的下标和当前位置构建一个图形数组
    if(StaticShap::getInstance()->collide(-1, 0, temp))
    {
        return;
    }
    x--;
}

void RLShap::rightMove()
{
    Point temp[4];
    makeShap(temp, index);//根据图形的下标和当前位置构建一个图形数组
    if(StaticShap::getInstance()->collide(1, 0, temp))
    {
        return;
    }
    x++;
}

bool RLShap::downMove()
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

void RLShap::makeShap(Point (&shapArr)[4], int shapI)
{
    for(int i = 0;i < 4;i++)
    {
        shapArr[i].x = shapLib[shapI][i].x+x;
        shapArr[i].y = shapLib[shapI][i].y+y;
    }
}
