#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>   //包含头文件 QMainWindow 窗口类
#include"choose.h"
#include"shop.h"
#include"list.h"


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT   //Q_OBJECT宏，允许类中使用信号和槽的机制

public:
    MainWindow(QWidget *parent = nullptr);  //构造函数
    ~MainWindow();

    //重写paintEvent事件 画背景图
    void paintEvent(QPaintEvent *);

    Choose * chooseScene = NULL;
    shop * shopScene =NULL;
    list * listScene = NULL;
    CatchGame * catchGameScene = NULL;
    MemoryGame * memoryGameScene = NULL;

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
