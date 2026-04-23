#include "choose.h"
#include<QMenuBar>
#include<QPainter>
#include"mypushbutton.h"
#include<qDebug>
#include<QTimer>
#include"code.h"

Choose::Choose(QWidget *parent)
    : QMainWindow{parent}
{
    //配置选择游戏场景
    this->setFixedSize(800,800);

    //设置图标
    this->setWindowIcon(QPixmap(":/res/game.png"));

    //设置标题
    this->setWindowTitle("选择游戏");

    //创建菜单栏
    QMenuBar * bar = menuBar();
    setMenuBar(bar);

    //创建开始菜单
    QMenu * startMenu = bar->addMenu("开始");

    //创建退出 菜单项
    QAction * quitAction = startMenu->addAction("退出");

    //点击退出 实现退出游戏
    connect(quitAction,&QAction::triggered,[=](){
        this->close();
    });

    //编程按钮
    // 编程按钮
    MyPushButton * codeBtn = new MyPushButton(":/res/code.png");
    codeBtn->setParent(this);
    codeBtn->move(200, 200);

    // 保存原始位置
    int codeBtnOriginalX = 200;
    int codeBtnOriginalY = 200;

    connect(codeBtn, &MyPushButton::clicked, [=](){
        // 下降
        codeBtn->zoom1();

        // 400ms 后强制恢复原位（不用 zoom2）
        QTimer::singleShot(400, this, [=](){
            codeBtn->move(codeBtnOriginalX, codeBtnOriginalY);
        });

        // 进入场景
        QTimer::singleShot(500, this, [=](){
            this->hide();
            codeScene->show();
        });
    });

    //code场景初始化
    codeScene = new code;
    // 监听 code 场景的返回按钮信号（新增这段）
    connect(codeScene, &code::codeBack, this, [=](){
        codeScene->hide();  // 隐藏 code 场景
        this->show();       // 重新显示 Choose 场景
    });

    //进入code场景（你已有的代码）
    connect(codeBtn,&MyPushButton::clicked,[=](){
        //做弹起特效
        codeBtn->zoom1();
        codeBtn->zoom2();

        //延时进入选择关卡场景中
        QTimer::singleShot(500,this,[=](){
            //自身隐藏
            this->hide();
            //显示选择关卡场景
            codeScene->show();
        });
    });

    //进入code场景
    connect(codeBtn,&MyPushButton::clicked,[=](){

        //做弹起特效
        codeBtn->zoom1();
        codeBtn->zoom2();

        //延时进入选择关卡场景中
        QTimer::singleShot(500,this,[=](){
            //自身隐藏
            this->hide();
            //显示选择关卡场景
            codeScene->show();

        });

      });

    MyPushButton * gameBtn = new MyPushButton(":/res/ggame.png");
    gameBtn->setParent(this);
    gameBtn->move(450, 200);

    int gameBtnOriginalX = 450;
    int gameBtnOriginalY = 200;

    connect(gameBtn, &MyPushButton::clicked, [=](){
        gameBtn->zoom1();

        QTimer::singleShot(400, this, [=](){
            gameBtn->move(gameBtnOriginalX, gameBtnOriginalY);
        });

        QTimer::singleShot(500, this, [=](){
            this->hide();
            gameSelectScene->show();
        });
    });

    // 初始化游戏场景
    gameSelectScene = new GameSelect;

    // 监听游戏场景的返回信号
    connect(gameSelectScene, &GameSelect::gameSelectBack, this, [=](){
        gameSelectScene->hide();  // 隐藏游戏场景
        this->show();             // 显示 Choose 场景
    });

    // 进入游戏场景
    connect(gameBtn, &MyPushButton::clicked, [=](){
        gameBtn->zoom1();
        gameBtn->zoom2();
        QTimer::singleShot(500, this, [=](){
            this->hide();               // 隐藏 Choose
            gameSelectScene->show();    // 显示游戏选择界面
        });
    });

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
            emit this->chooseBack();
        });

    });

}

void Choose::paintEvent(QPaintEvent *){

    //加载背景
    QPainter painter(this);
    QPixmap pix;
    pix.load(":/res/choose.jpg");
    painter.drawPixmap(0,0,this->width(),this->height(),pix);

    //加载标题
    pix.load("");
    painter.drawPixmap((this->width()-pix.width())*0.5,30,pix.width(),pix.height(),pix);
}
