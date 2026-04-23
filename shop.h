#ifndef SHOP_H
#define SHOP_H

#include <QMainWindow>

class shop : public QMainWindow
{
    Q_OBJECT
public:
    explicit shop(QWidget *parent = nullptr);

    //重写绘图事件
    void paintEvent(QPaintEvent *);

signals:
    void shopBack();
};

#endif // SHOP_H
