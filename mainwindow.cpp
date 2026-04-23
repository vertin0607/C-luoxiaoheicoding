#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QPainter>
#include"mypushbutton.h"
#include<QDebug>
#include<QTimer>
#include "starmanager.h"
#include "catchgame.h"
#include "memorygame.h"

//命名规范
//类名 首字母大写，单词和单词之间首字母大写
//函数名和变量名称  首字母可以小写，单词和单词之间首字母大写

//快捷键
//注释  ctrl + /
//运行  ctrl + r
//编译  ctrl + b
//字体的缩放 ctrl + 鼠标滚轮
//查找  ctrl + f
//整行移动 ctrl + shift + 上或下
//帮助文档 F1  第二种 点击左侧按钮  第三种
//自动对齐 ctrl + i
//同名之间的.h 和 .cpp 切换   F4


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 固定窗口大小
    setFixedSize(800, 800);

    // 设置图标
    setWindowIcon(QIcon(":/res/cat.gif"));

    // 设置标题
    setWindowTitle("罗小黑爱编程");

    // ========== 1. 先创建所有场景（顺序很重要）==========

    // 选择关卡场景
    chooseScene = new Choose;

    // 商店场景
    shopScene = new shop;

    // 游戏场景（必须在任务场景之前创建）
    catchGameScene = new CatchGame;
    memoryGameScene = new MemoryGame;

    // 任务场景（在游戏场景之后创建）
    listScene = new list;

    // ========== 2. 设置任务场景的游戏指针 ==========
    listScene->setGameScenes(catchGameScene, memoryGameScene);

    // ========== 3. 连接任务跳转信号 ==========
    connect(listScene, &list::gotoCatchGame, this, [=](){
        qDebug() << "跳转接食物游戏";
        listScene->hide();
        catchGameScene->show();
    });

    connect(listScene, &list::gotoMemoryGame, this, [=](){
        qDebug() << "跳转记忆翻牌";
        listScene->hide();
        memoryGameScene->show();
    });

    // ========== 4. 连接游戏返回任务界面 ==========
    connect(catchGameScene, &CatchGame::catchGameBack, this, [=](){
        catchGameScene->hide();
        listScene->show();
    });

    connect(memoryGameScene, &MemoryGame::memoryGameBack, this, [=](){
        memoryGameScene->hide();
        listScene->show();
    });

    // ========== 5. 连接各场景返回主窗口 ==========

    // 选择关卡返回
    connect(chooseScene, &Choose::chooseBack, this, [=](){
        chooseScene->hide();
        this->show();
    });

    // 商店返回
    connect(shopScene, &shop::shopBack, this, [=](){
        shopScene->hide();
        this->show();
    });

    // 任务返回
    connect(listScene, &list::listBack, this, [=](){
        listScene->hide();
        this->show();
    });

    // ========== 6. 主窗口按钮 ==========

    // 商店按钮
    MyPushButton *shopBtn = new MyPushButton(":/res/shop.png");
    shopBtn->setParent(this);
    shopBtn->move(70, 400);
    connect(shopBtn, &MyPushButton::clicked, [=](){
        shopBtn->zoom1();
        shopBtn->zoom2();
        QTimer::singleShot(500, this, [=](){
            this->hide();
            shopScene->show();
        });
    });

    // 任务按钮
    MyPushButton *listBtn = new MyPushButton(":/res/list.png");
    listBtn->setParent(this);
    listBtn->move(70, 600);
    connect(listBtn, &MyPushButton::clicked, [=](){
        listBtn->zoom1();
        listBtn->zoom2();
        QTimer::singleShot(500, this, [=](){
            this->hide();
            listScene->show();
        });
    });

    // 开始游戏按钮
    MyPushButton *startBtn = new MyPushButton(":/res/game.png");
    startBtn->setParent(this);
    startBtn->move(100, 100);
    connect(startBtn, &MyPushButton::clicked, [=](){
        startBtn->zoom1();
        startBtn->zoom2();
        QTimer::singleShot(500, this, [=](){
            this->hide();
            chooseScene->show();
        });
    });

    // ========== 7. 初始化星星管理器 ==========
    StarManager::instance();
    connect(StarManager::instance(), &StarManager::starsChanged, [=](int count){
        qDebug() << "当前星星:" << count;
    });
}

void MainWindow::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    QPixmap background;
    background.load(":/res/background.gif");
    painter.drawPixmap(0, 0, this->width(), this->height(), background);

    // 画背景上图标
    background.load(":/res/cat.gif");
    background = background.scaled(background.width() * 2, background.height() * 2);
    painter.drawPixmap(260, 420, background);
}

MainWindow::~MainWindow()
{
    delete ui;
}
