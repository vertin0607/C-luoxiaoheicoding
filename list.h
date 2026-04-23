#ifndef LIST_H
#define LIST_H

#include <QMainWindow>
#include <QVector>
#include <QLabel>
#include <QPushButton>
#include <QWidget>

class TaskItem;
class CatchGame;      // 前向声明
class MemoryGame;     // 前向声明

class list : public QMainWindow
{
    Q_OBJECT
public:
    explicit list(QWidget *parent = nullptr);
    ~list();
    void paintEvent(QPaintEvent *);
    void showEvent(QShowEvent *event);

    // 设置游戏场景指针（从外部传入）
    void setGameScenes(CatchGame *catchGame, MemoryGame *memoryGame);

signals:
    void listBack();
    void gotoCatchGame();   // 跳转接食物
    void gotoMemoryGame();  // 跳转翻牌

private slots:
    void loadTasks();
    void onTaskClicked(int taskId, QString title, QString url, bool isGame, int gameId);
    void completeCurrentTask();

private:
    void setupUI();
    void updateStarsDisplay();

    QVector<TaskItem*> taskItems;
    QWidget *taskContainer = nullptr;
    int currentTaskId = -1;
    bool currentIsGame = false;

    QLabel *starsLabel;
    QPushButton *confirmBtn;

    // 游戏场景指针
    CatchGame *catchGameScene = nullptr;
    MemoryGame *memoryGameScene = nullptr;
};

#endif // LIST_H
