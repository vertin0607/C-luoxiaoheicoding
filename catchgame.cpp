#include "catchgame.h"
#include "mypushbutton.h"
#include <QPainter>
#include <QDebug>
#include <QTimer>
#include <QKeyEvent>
#include <QRandomGenerator>
#include"starmanager.h"

CatchGame::CatchGame(QWidget *parent)
    : QMainWindow{parent}
{
    this->setFixedSize(800, 800);
    this->setWindowIcon(QPixmap(":/res/game.png"));
    this->setWindowTitle("接嘿咻游戏");

    // 分数标签
    scoreLabel = new QLabel("分数: 0", this);
    scoreLabel->setGeometry(650, 20, 130, 40);
    scoreLabel->setFont(QFont("Microsoft YaHei", 16, QFont::Bold));
    scoreLabel->setStyleSheet("color: white; background: rgba(0,0,0,0.5); border-radius: 5px; padding: 5px;");
    scoreLabel->setAlignment(Qt::AlignCenter);

    // 小人
    playerLabel = new QLabel(this);
    playerLabel->setGeometry(playerX, playerY, playerWidth, playerHeight);
    playerLabel->setPixmap(QPixmap(":/res/cat.gif").scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    playerLabel->setStyleSheet("background: transparent;");
    playerLabel->hide();  // 初始隐藏，开始游戏后显示

    // 返回按钮
    MyPushButton *backBtn = new MyPushButton(":/res/back.png");
    backBtn->setParent(this);
    backBtn->move(20, 20);
    connect(backBtn, &MyPushButton::clicked, [=](){
        backBtn->zoom1();
        backBtn->zoom2();
        QTimer::singleShot(300, this, [=](){
            resetGame();  // 清理游戏状态
            emit catchGameBack();
        });
    });

    // ========== 开始游戏按钮（改为成员变量，方便重复使用）==========
    // 开始按钮（蓝色文字版）
    startBtn = new QPushButton("开始游戏", this);
    startBtn->setGeometry(325, 350, 150, 60);
    startBtn->setFont(QFont("Microsoft YaHei", 16, QFont::Bold));
    startBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: #4CAF50;"
        "   color: white;"
        "   border-radius: 10px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #45a049;"
        "}"
        );

    // 连接信号用 QPushButton 的 clicked
    connect(startBtn, &QPushButton::clicked, this, &CatchGame::startGame);

    // 初始化定时器
    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &CatchGame::updateGame);

    spawnTimer = new QTimer(this);
    connect(spawnTimer, &QTimer::timeout, this, &CatchGame::spawnItem);

    moveTimer = new QTimer(this);
    connect(moveTimer, &QTimer::timeout, this, &CatchGame::smoothMove);
}

CatchGame::~CatchGame()
{
    resetGame();
}

// ========== 新增：完全重置游戏状态 ==========
void CatchGame::resetGame()
{
    // 停止所有定时器
    gameTimer->stop();
    spawnTimer->stop();
    moveTimer->stop();
    isGameRunning = false;

    // 清理所有掉落物
    for(auto item : fallingItems) {
        if(item) delete item;
    }
    fallingItems.clear();
    itemTypes.clear();
    itemSpeeds.clear();

    // 重置移动状态
    movingLeft = false;
    movingRight = false;
    currentSpeed = 0;

    // 隐藏游戏元素
    playerLabel->hide();
    scoreLabel->setText("分数: 0");

    // 清理游戏结束界面（如果有）
    QList<QLabel*> labels = findChildren<QLabel*>();
    for(QLabel *label : labels) {
        // 删除动态创建的游戏结束标签（通过objectName识别）
        if(label->objectName().startsWith("temp_")) {
            delete label;
        }
    }

    // 显示开始按钮
    startBtn->show();
}

void CatchGame::startGame()
{
    // ========== 完全重置所有状态 ==========
    score = 0;
    speedMultiplier = 1.0;
    baseFallSpeed = 2.0;  // 降低初始速度
    spawnInterval = 1500;
    currentSpeed = 0;
    movingLeft = false;
    movingRight = false;
    playerX = 350;

    // 清理旧掉落物（保险起见）
    for(auto item : fallingItems) {
        if(item) delete item;
    }
    fallingItems.clear();
    itemTypes.clear();
    itemSpeeds.clear();

    // 更新显示
    scoreLabel->setText("分数: 0");
    playerLabel->setGeometry(playerX, playerY, playerWidth, playerHeight);
    playerLabel->show();
    updatePlayerPosition();

    // 隐藏开始按钮
    startBtn->hide();

    // 启动游戏
    isGameRunning = true;
    gameTimer->start(gameSpeed);
    spawnTimer->start(spawnInterval);
    moveTimer->start(16);
}

void CatchGame::spawnItem()
{
    if(!isGameRunning) return;

    int type = QRandomGenerator::global()->bounded(100) < 80 ? 0 : 1;
    int x = QRandomGenerator::global()->bounded(700);

    QLabel *item = new QLabel(this);
    item->setGeometry(x, -60, 60, 60);
    item->setStyleSheet("background: transparent;");

    if(type == 0) {
        item->setPixmap(QPixmap(":/res/heixiu.png").scaled(60, 60, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        item->setPixmap(QPixmap(":/res/list.png").scaled(60, 60, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }

    item->show();
    fallingItems.append(item);
    itemTypes.append(type);

    // 速度随分数增加
    double individualSpeed = baseFallSpeed * speedMultiplier * (0.8 + QRandomGenerator::global()->bounded(40) / 100.0);
    itemSpeeds.append(individualSpeed);

    // 加速生成
    if(spawnInterval > 400) {
        spawnInterval -= 30;
        spawnTimer->setInterval(spawnInterval);
    }
}

void CatchGame::updateGame()
{
    if(!isGameRunning) return;

    for(int i = fallingItems.size() - 1; i >= 0; i--) {
        QLabel *item = fallingItems[i];
        if(!item) continue;  // 安全检查

        double speed = itemSpeeds[i];
        int newY = item->y() + speed;

        item->move(item->x(), newY);

        checkCollision(item, itemTypes[i]);

        if(newY > 850) {
            delete item;
            fallingItems[i] = nullptr;  // 标记为空
            fallingItems.removeAt(i);
            itemTypes.removeAt(i);
            itemSpeeds.removeAt(i);
        }
    }
}

// ========== 修改：降低移动参数 ==========
void CatchGame::smoothMove()
{
    if(!isGameRunning) return;

    // 降低加速度和最大速度
    const double accel = 0.8;        // 原来是 2，现在 0.8（启动更慢）
    const double maxSpd = 6;         // 原来是 15，现在 6（最高速度降低）
    const double fric = 0.9;         // 原来是 0.85，现在 0.9（滑行更久但更慢）

    if(movingLeft && !movingRight) {
        currentSpeed -= accel;
    } else if(movingRight && !movingLeft) {
        currentSpeed += accel;
    } else {
        currentSpeed *= fric;
    }

    // 限制最大速度
    if(currentSpeed > maxSpd) currentSpeed = maxSpd;
    if(currentSpeed < -maxSpd) currentSpeed = -maxSpd;

    // 速度阈值降低
    if(qAbs(currentSpeed) < 0.3) currentSpeed = 0;

    // 应用移动（步长更小）
    if(qAbs(currentSpeed) > 0.1) {
        playerX += currentSpeed;

        // 边界限制
        if(playerX < 0) {
            playerX = 0;
            currentSpeed = 0;
        }
        if(playerX > 700) {
            playerX = 700;
            currentSpeed = 0;
        }

        updatePlayerPosition();
    }
}

void CatchGame::keyPressEvent(QKeyEvent *event)
{
    if(!isGameRunning) return;

    switch(event->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        movingLeft = true;
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        movingRight = true;
        break;
    }
}

void CatchGame::keyReleaseEvent(QKeyEvent *event)
{
    switch(event->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        movingLeft = false;
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        movingRight = false;
        break;
    }
}

void CatchGame::checkCollision(QLabel *item, int type)
{
    if(!item) return;

    QRect itemRect(item->x() + 10, item->y() + 10, 40, 40);
    QRect playerRect(playerX + 20, playerY + 30, 60, 50);

    if(itemRect.intersects(playerRect)) {
        if(type == 0) {
            score++;
            scoreLabel->setText(QString("分数: %1").arg(score));

            // 每5分增加难度
            if(score % 5 == 0) {
                speedMultiplier += 0.12;   // 降低增幅
                baseFallSpeed += 0.25;     // 降低增幅
            }

            int index = fallingItems.indexOf(item);
            if(index >= 0) {
                delete fallingItems.takeAt(index);
                itemTypes.removeAt(index);
                itemSpeeds.removeAt(index);
            }
        } else {
            endGame(false);
        }
    }
}

void CatchGame::endGame(bool win)
{
    if(score >= 70) {
        if(!StarManager::instance()->isTaskCompleted(101)) {
            StarManager::instance()->completeTask(101);
            StarManager::instance()->addStars(1);

            QLabel *taskLabel = new QLabel("⭐ 任务完成：接嘿咻70分！+1★", this);
            taskLabel->setGeometry(200, 200, 400, 50);
            taskLabel->setFont(QFont("Microsoft YaHei", 16, QFont::Bold));
            taskLabel->setStyleSheet("color: #FFD700; background: rgba(0,0,0,0.7); border-radius: 10px;");
            taskLabel->setAlignment(Qt::AlignCenter);
            taskLabel->show();
            QTimer::singleShot(2000, taskLabel, &QLabel::deleteLater);
        }
    }
    isGameRunning = false;
    gameTimer->stop();
    spawnTimer->stop();
    moveTimer->stop();

    // 标记所有掉落物为临时对象，方便清理
    for(auto item : fallingItems) {
        if(item) item->setObjectName("temp_item");
    }

    // 创建游戏结束标签（标记为临时）
    QLabel *gameOverLabel = new QLabel("游戏结束!", this);
    gameOverLabel->setObjectName("temp_gameover");
    gameOverLabel->setGeometry(250, 300, 300, 100);
    gameOverLabel->setFont(QFont("Microsoft YaHei", 30, QFont::Bold));
    gameOverLabel->setStyleSheet("color: red; background: white; border-radius: 10px;");
    gameOverLabel->setAlignment(Qt::AlignCenter);
    gameOverLabel->show();

    QLabel *finalScoreLabel = new QLabel(QString("最终分数: %1").arg(score), this);
    finalScoreLabel->setObjectName("temp_finalscore");
    finalScoreLabel->setGeometry(250, 420, 300, 60);
    finalScoreLabel->setFont(QFont("Microsoft YaHei", 20, QFont::Bold));
    finalScoreLabel->setStyleSheet("color: black; background: white;");
    finalScoreLabel->setAlignment(Qt::AlignCenter);
    finalScoreLabel->show();

    // 显示重新开始提示
    QLabel *restartLabel = new QLabel("点击开始按钮重新开始", this);
    restartLabel->setObjectName("temp_restart");
    restartLabel->setGeometry(250, 500, 300, 40);
    restartLabel->setFont(QFont("Microsoft YaHei", 14));
    restartLabel->setStyleSheet("color: #666; background: transparent;");
    restartLabel->setAlignment(Qt::AlignCenter);
    restartLabel->show();

    // 3秒后清理并显示开始按钮
    QTimer::singleShot(3000, this, [=](){
        // 清理所有临时标签
        delete gameOverLabel;
        delete finalScoreLabel;
        delete restartLabel;

        // 清理剩余掉落物
        for(auto item : fallingItems) {
            if(item) delete item;
        }
        fallingItems.clear();
        itemTypes.clear();
        itemSpeeds.clear();

        // 隐藏小人
        playerLabel->hide();

        // 重置分数显示
        scoreLabel->setText("分数: 0");

        // 显示开始按钮
        startBtn->show();

        // 重置状态变量
        score = 0;
        speedMultiplier = 1.0;
        baseFallSpeed = 2.0;
        spawnInterval = 1500;
        currentSpeed = 0;
        movingLeft = false;
        movingRight = false;
        playerX = 350;
    });
}

void CatchGame::updatePlayerPosition()
{
    playerLabel->move(playerX, playerY);
}

void CatchGame::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    QPixmap pix;
    pix.load(":/res/background.gif");
    painter.drawPixmap(0, 0, this->width(), this->height(), pix);
}

void CatchGame::closeEvent(QCloseEvent *event)
{
    resetGame();
    event->accept();
}
