#include "mainwindow.h"

#include <QApplication>

//argc命名行变量的数量 argv命令行变量的数组
int main(int argc, char *argv[])
{
    //a应用程序对象，在Qt中，应用程序对象有且只有一个
    QApplication a(argc, argv);
    //窗口对象 MainWindow父类 —> Main
    MainWindow w;
    //窗口对象，默认不显示，必须调用show方法显示窗口
    w.show();
    //让应用程序对象进入消息循环
    //让代码阻塞到这行
    return a.exec();
}
