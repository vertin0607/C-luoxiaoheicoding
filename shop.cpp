#include "shop.h"
#include"mypushbutton.h"
#include<QPainter>
#include<QTimer>

shop::shop(QWidget *parent)
    : QMainWindow{parent}
{
    //配置选择游戏场景
    this->setFixedSize(800,800);

    //设置图标
    this->setWindowIcon(QPixmap(":/res/shop.png"));

    //设置标题
    this->setWindowTitle("商店");

    //返回按钮
    MyPushButton * backBtn = new MyPushButton(":/res/back.png");
    backBtn->setParent(this);
    backBtn->move(this->width()-backBtn->width(),this->height()-backBtn->height());

    //点击返回
    connect(backBtn,&MyPushButton::clicked,[=](){
        backBtn->zoom1();
        backBtn->zoom2();

        //告诉主场景 我返回了，主场景监听choose的返回按钮
        QTimer::singleShot(500,this,[=](){
            emit this->shopBack();
        });
    });



}

void shop::paintEvent(QPaintEvent *){

    //加载背景
    QPainter painter(this);
    QPixmap pix;
    pix.load(":/res/background.gif");
    painter.drawPixmap(0,0,this->width(),this->height(),pix);

    //加载标题
    pix.load("");
    painter.drawPixmap((this->width()-pix.width())*0.5,30,pix.width(),pix.height(),pix);
}
