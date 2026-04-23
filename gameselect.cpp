#include "gameselect.h"
#include <QPainter>
#include <QPushButton>
#include <QTimer>
#include <QLabel>
#include <QDebug>

GameSelect::GameSelect(QWidget *parent)
    : QMainWindow{parent}
{
    setFixedSize(800, 800);
    setWindowIcon(QPixmap(":/res/game.png"));
    setWindowTitle("选择游戏");

    setupUI();
}

GameSelect::~GameSelect()
{
}

void GameSelect::setupUI()
{
    // 返回按钮
    QPushButton *backBtn = new QPushButton("返回", this);
    backBtn->setGeometry(20, 20, 80, 40);
    backBtn->setFont(QFont("Microsoft YaHei", 12, QFont::Bold));
    backBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: #757575;"
        "   color: white;"
        "   border-radius: 8px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #616161;"
        "}"
        );

    connect(backBtn, &QPushButton::clicked, [=](){
        emit gameSelectBack();
    });

    // 初始化游戏场景
    catchGameScene = new CatchGame;
    connect(catchGameScene, &CatchGame::catchGameBack, this, [=](){
        catchGameScene->hide();
        this->show();
    });

    memoryGameScene = new MemoryGame;
    connect(memoryGameScene, &MemoryGame::memoryGameBack, this, [=](){
        memoryGameScene->hide();
        this->show();
    });

    // ========== 游戏按钮：蓝色底 + 文字 ==========

    // 接食物游戏按钮
    createGameButton("接食物", 200, 250, 1);

    // 记忆翻牌游戏按钮
    createGameButton("记忆翻牌", 500, 250, 2);
}

void GameSelect::createGameButton(const QString &name, int x, int y, int gameId)
{
    QPushButton *btn = new QPushButton(name, this);
    btn->setGeometry(x, y, 150, 80);
    btn->setFont(QFont("Microsoft YaHei", 16, QFont::Bold));

    // 蓝色背景样式
    btn->setStyleSheet(
        "QPushButton {"
        "   background-color: #2196F3;"  // 蓝色
        "   color: white;"
        "   border: none;"
        "   border-radius: 12px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #1976D2;"  // 深蓝
        "}"
        "QPushButton:pressed {"
        "   background-color: #0D47A1;"    // 更深
        "}"
        );

    connect(btn, &QPushButton::clicked, [=](){
        // 按下效果：稍微缩小
        btn->setGeometry(x + 5, y + 5, 140, 70);

        QTimer::singleShot(150, this, [=](){
            // 恢复
            btn->setGeometry(x, y, 150, 80);

            // 进入游戏
            this->hide();
            if(gameId == 1) {
                catchGameScene->show();
            } else if(gameId == 2) {
                memoryGameScene->show();
            }
        });
    });
}

void GameSelect::paintEvent(QPaintEvent *)
{
    QPainter painter(this);

    // 画背景
    QPixmap pix;
    if(pix.load(":/res/background.gif")) {
        painter.drawPixmap(0, 0, width(), height(), pix);
    } else {
        painter.fillRect(rect(), QColor(50, 50, 50));
    }

    // 标题背景条
    painter.fillRect(0, 0, 800, 80, QColor(0, 0, 0, 150));

    // 标题
    painter.setPen(Qt::white);
    painter.setFont(QFont("Microsoft YaHei", 24, QFont::Bold));
    painter.drawText(0, 20, 800, 40, Qt::AlignCenter, "选择游戏");
}
