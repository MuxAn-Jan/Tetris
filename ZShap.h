#ifndef ZSHAP_H
#define ZSHAP_H

#include "Shap.h"

class ZShap : public Shap
{
public:
    ZShap();
    
    void change() override;
    void show() override;
    
    void leftMove() override;
    void rightMove() override;
    bool downMove() override;
    
private:
    void makeShap(Point(&shapArr)[4], int shapI);//构建一个图形数组，参数2是图形下标
private:
	static Point shapLib[2][4];
};

#endif // ZSHAP_H
