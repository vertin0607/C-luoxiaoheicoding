// 在 petmainwindow.h 文件中
#ifndef PETMAINWINDOW_H
#define PETMAINWINDOW_H

#include <QObject>

class PetMainWindow : public QObject  // 根据您的类名修改
{
    Q_OBJECT  // 必须在类定义的第一行

public:
    explicit PetMainWindow(QObject *parent = nullptr);  // 根据您的类名修改

public slots:  // 槽函数必须紧跟在Q_OBJECT之后
    void mySlot();  // 修改为您的实际槽函数名

signals:
    void mySignal();  // 修改为您的实际信号名
};

#endif // PETMAINWINDOW_H
