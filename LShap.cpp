#include "LShap.h"
#include <cstdlib>
#include "Utils.h"
#include "StaticShap.h"

Point LShap::shapLib[4][4] = { //这种初始化方式是C++11语法
		{{0,0},{0,-1},{0,-2},{1,0}},//正L1	
		{{0,0},{0,1},{1,0},{2,0}},//正L2
		{{0,0},{-1,0},{0,1},{0,2}},//正L3	
		{{0,0},{0,-1},{-1,0},{-2,0}}//正L4
	};

LShap::LShap()
{
    index = rand()%4;//4种形态
    x = WIDTH/2;
    y = 2;
}

void LShap::change()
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

void LShap::show()
{
    //画出图形
    for(int i = 0;i < 4;i++)
    {
        int lx = shapLib[index][i].x+x;
        int ly = shapLib[index][i].y+y;
        Utils::drawPoint(lx, ly);
    }
}

void LShap::leftMove()
{
    Point temp[4];
    makeShap(temp, index);//根据图形的下标和当前位置构建一个图形数组
    if(StaticShap::getInstance()->collide(-1, 0, temp))
    {
        return;
    }
    x--;
}

void LShap::rightMove()
{
    Point temp[4];
    makeShap(temp, index);//根据图形的下标和当前位置构建一个图形数组
    if(StaticShap::getInstance()->collide(1, 0, temp))
    {
        return;
    }
    x++;
}

bool LShap::downMove()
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

void LShap::makeShap(Point (&shapArr)[4], int shapI)
{
    for(int i = 0;i < 4;i++)
    {
        shapArr[i].x = shapLib[shapI][i].x+x;
        shapArr[i].y = shapLib[shapI][i].y+y;
    }
}
