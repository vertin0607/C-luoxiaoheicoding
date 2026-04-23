#ifndef CHOOSE_H
#define CHOOSE_H

#include"code.h"
#include"gameselect.h"  // 添加这行：包含新类的头文件

#include <QMainWindow>

class Choose : public QMainWindow
{
    Q_OBJECT
public:
    explicit Choose(QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *);

    code * codeScene = NULL;
    GameSelect * gameSelectScene = NULL;  // 添加这行：游戏场景指针

signals:
    void chooseBack();
};

#endif // CHOOSE_H
