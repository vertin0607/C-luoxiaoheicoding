#include "mypushbutton.h"
#include<QDebug>
#include<QPropertyAnimation>

// MyPushButton::MyPushButton(QWidget *parent)
//     : QWidget{parent}
// {}
MyPushButton::MyPushButton(QString normalImg,QString pressImg){
    this->normalImgPath=normalImg;
    this->pressImgPath=pressImg;

    // 无论有没有图片，都设置默认大小
    this->setFixedSize(150,150);

    QPixmap pix;
    bool ret=pix.load(normalImg);

    if(!ret){
        qDebug()<<"图片加载失败，使用纯文字按钮";
        // 透明背景，无边框
        this->setStyleSheet("QPushButton{background: transparent; border: none;}");
        return;
    }

    // 有图片时：设置透明背景，但保留图标
    this->setStyleSheet("QPushButton{border:none; background:transparent;}");
    this->setIcon(pix);
    this->setIconSize(QSize(150,150));

    // 关键：如果没有文字，图标居中；如果有文字，图标会左移
    // 所以纯文字按钮不要调 setIcon
}



void MyPushButton::zoom1(){
    //创建动态对象
    QPropertyAnimation * animation = new QPropertyAnimation(this,"geometry");
    //设置时间间隔
    animation->setDuration(200);

    //起始位置
    animation->setStartValue(QRect(this->x(),this->y(),this->width(),this->height()));

    //结束位置
    animation->setEndValue(QRect(this->x(),this->y()+10,this->width(),this->height()));

    //设置弹跳曲线
    animation->setEasingCurve(QEasingCurve::OutBounce);

    //执行动画
    animation->start();
};
void MyPushButton::zoom2(){
    //创建动态对象
    QPropertyAnimation * animation = new QPropertyAnimation(this,"geometry");
    //设置时间间隔
    animation->setDuration(200);

    //起始位置
    animation->setStartValue(QRect(this->x(),this->y()+10,this->width(),this->height()));

    //结束位置
    animation->setEndValue(QRect(this->x(),this->y(),this->width(),this->height()));

    //设置弹跳曲线
    animation->setEasingCurve(QEasingCurve::OutBounce);

    //执行动画
    animation->start();


};
