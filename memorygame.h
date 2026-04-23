#ifndef MEMORYGAME_H
#define MEMORYGAME_H

#include <QMainWindow>
#include <QPushButton>
#include <QTimer>
#include <QVector>
#include <QLabel>
#include <QElapsedTimer>
#include <QCloseEvent>

class MemoryGame : public QMainWindow
{
    Q_OBJECT
public:
    explicit MemoryGame(QWidget *parent = nullptr);
    ~MemoryGame();
    void paintEvent(QPaintEvent *);
    void closeEvent(QCloseEvent *event);

signals:
    void memoryGameBack();

private slots:
    void startGame();
    void hideAllCards();  // 现在也是槽函数
    void onCardClicked(int index);
    void checkMatch();
    void updateTimer();

private:
    void setupUI();
    void createCards();
    void shuffleCards();
    void showAllCards();
    void flipCard(int index, bool show);
    void endGame(bool win);

    QVector<QPushButton*> cards;
    QVector<int> cardTypes;
    QVector<bool> isFlipped;
    QVector<bool> isMatched;

    QTimer *showTimer;
    QTimer *checkTimer;
    QTimer *gameTimer;
    QElapsedTimer *elapsedTimer;

    QLabel *timerLabel;
    QLabel *progressLabel;
    QPushButton *startBtn = nullptr;  // 添加：开始按钮成员

    int firstSelected = -1;
    int secondSelected = -1;
    int matchedPairs = 0;
    bool isChecking = false;
    bool isGameRunning = false;

    const int ROWS = 4;
    const int COLS = 4;
    const int CARD_WIDTH = 120;
    const int CARD_HEIGHT = 160;
    const int SPACING = 20;

    QStringList cardImages = {
        ":/res/1.jpg", ":/res/2.jpg", ":/res/3.jpg", ":/res/4.jpg",
        ":/res/5.jpg", ":/res/6.jpg", ":/res/dilei.jpg", ":/res/heixiu.png"
    };
};

#endif // MEMORYGAME_H
