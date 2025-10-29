#ifndef SHAP_H
#define SHAP_H

#include <cstdio>
#include "Utils.h"

class Shap
{
public:
    Shap();
    //虚析构函数的作用，纯虚函数也要写函数体，所以这里没有必要纯虚
    virtual ~Shap(){}
    
    //在基类中定义子类应该有的行为，在子类中实现
	virtual void change() = 0;//变形
	virtual void show() = 0;//显示
    virtual void leftMove() = 0;//左移
    virtual void rightMove() = 0;//右移
    virtual bool downMove() = 0;//下移  返回true表示到底了，需要创建新图形

protected:
	int index;//图形的下标
	int x, y;//图形位置
};
#endif // SHAP_H
