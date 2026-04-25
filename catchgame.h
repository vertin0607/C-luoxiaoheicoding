#ifndef CATCHGAME_H
#define CATCHGAME_H

#include <QMainWindow>
#include <QLabel>
#include <QTimer>
#include <QKeyEvent>
#include <QRandomGenerator>
#include <QPushButton>

class MyPushButton;  // 前向声明

class CatchGame : public QMainWindow
{
    Q_OBJECT
public:
    explicit CatchGame(QWidget *parent = nullptr);
    ~CatchGame();

    void paintEvent(QPaintEvent *);
    void keyPressEvent(QKeyEvent *event);
    void keyReleaseEvent(QKeyEvent *event);
    void closeEvent(QCloseEvent *event);

signals:
    void catchGameBack();
    void gameOver(int finalScore);

private slots:
    void spawnItem();
    void updateGame();
    void startGame();      // 现在作为槽函数
    void smoothMove();

private:
    QLabel *playerLabel;
    QLabel *scoreLabel;
    QPushButton *startBtn;  // 改为成员变量，方便重复使用
    QVector<QLabel*> fallingItems;
    QVector<int> itemTypes;
    QVector<double> itemSpeeds;

    int score = 0;
    int playerX = 350;
    const int playerY = 650;
    const int playerWidth = 100;
    const int playerHeight = 100;

    QTimer *moveTimer;
    bool movingLeft = false;
    bool movingRight = false;
    double currentSpeed = 0;

    QTimer *gameTimer;
    QTimer *spawnTimer;
    int gameSpeed = 16;
    int spawnInterval = 1500;

    double baseFallSpeed = 2.0;   // 降低初始速度
    double speedMultiplier = 1.0;

    bool isGameRunning = false;

    void checkCollision(QLabel *item, int type);
    void endGame(bool win);
    void updatePlayerPosition();
    void resetGame();  // 新增：完全重置游戏
};

#endif // CATCHGAME_H
