#include "RectShap.h"
#include "Utils.h"
#include "StaticShap.h"

Point RectShap::shapLib[1][4] = { //这种初始化方式是C++11语法
		{{0,0},{-1,-1},{-1,0},{0,-1}}//方块	
	};

RectShap::RectShap()
{
    index = 0;
    x = WIDTH/2;
    y = 2;
}

void RectShap::change()
{
    //变形什么都不用做
}

void RectShap::show()
{
    //画出图形
    for(int i = 0;i < 4;i++)
    {
        int lx = shapLib[index][i].x+x;
        int ly = shapLib[index][i].y+y;
        Utils::drawPoint(lx, ly);
    }
}

void RectShap::leftMove()
{
    Point temp[4];
    makeShap(temp, index);//根据图形的下标和当前位置构建一个图形数组
    if(StaticShap::getInstance()->collide(-1, 0, temp))
    {
        return;
    }
    x--;
}

void RectShap::rightMove()
{
    Point temp[4];
    makeShap(temp, index);//根据图形的下标和当前位置构建一个图形数组
    if(StaticShap::getInstance()->collide(1, 0, temp))
    {
        return;
    }
    x++;
}

bool RectShap::downMove()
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

void RectShap::makeShap(Point (&shapArr)[4], int shapI)
{
    for(int i = 0;i < 4;i++)
    {
        shapArr[i].x = shapLib[shapI][i].x+x;
        shapArr[i].y = shapLib[shapI][i].y+y;
    }
}