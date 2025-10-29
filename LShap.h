#ifndef LSHAP_H
#define LSHAP_H

#include "Shap.h"

class LShap : public Shap
{
public:
    LShap();
    
    void change() override;
    void show() override; 
    void leftMove() override;
    void rightMove() override;
    bool downMove() override;
    
private:
    void makeShap(Point(&shapArr)[4], int shapI);//构建一个图形数组，参数2是图形下标
private:
	static Point shapLib[4][4];
};

#endif // LSHAP_H
