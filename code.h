#ifndef CODE_H
#define CODE_H

#include <QMainWindow>

class code : public QMainWindow
{
    Q_OBJECT
public:
    explicit code(QWidget *parent = nullptr);
    //重写绘图事件
    void paintEvent(QPaintEvent *);


signals:
    void codeBack();
};

#endif // CODE_H
