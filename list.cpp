#include "list.h"
#include "mypushbutton.h"
#include "starmanager.h"
#include "taskitem.h"
#include "catchgame.h"
#include "memorygame.h"
#include <QPainter>
#include <QTimer>
#include <QDesktopServices>
#include <QUrl>
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QDebug>
#include <QShowEvent>

list::list(QWidget *parent)
    : QMainWindow{parent}
{
    setFixedSize(800, 800);
    setWindowIcon(QPixmap(":/res/list.png"));
    setWindowTitle("任务列表");

    setupUI();
}

list::~list()
{
    if(taskContainer) {
        delete taskContainer;
    }
}

void list::setGameScenes(CatchGame *catchGame, MemoryGame *memoryGame)
{
    catchGameScene = catchGame;
    memoryGameScene = memoryGame;
}

void list::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);

    StarManager::instance()->checkDailyReset();
    loadTasks();
    updateStarsDisplay();

    confirmBtn->hide();
    currentTaskId = -1;
    currentIsGame = false;
}

void list::setupUI()
{
    // 星星显示
    starsLabel = new QLabel(this);
    starsLabel->setGeometry(620, 20, 160, 40);
    updateStarsDisplay();

    connect(StarManager::instance(), &StarManager::starsChanged, this, &list::updateStarsDisplay);

    // 返回按钮
    MyPushButton *backBtn = new MyPushButton(":/res/back.png");
    backBtn->setParent(this);
    backBtn->move(20, 20);
    connect(backBtn, &MyPushButton::clicked, [=](){
        backBtn->zoom1();
        QTimer::singleShot(300, this, [=](){
            emit listBack();
        });
    });

    // 确认按钮
    confirmBtn = new QPushButton(this);
    confirmBtn->setGeometry(250, 720, 300, 50);
    confirmBtn->setFont(QFont("Microsoft YaHei", 16, QFont::Bold));
    confirmBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: #FFD700;"
        "   color: #333;"
        "   border-radius: 25px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #FFC107;"
        "}"
        );
    confirmBtn->hide();

    connect(confirmBtn, &QPushButton::clicked, this, &list::completeCurrentTask);
}

void list::loadTasks()
{
    qDebug() << "加载任务列表...";

    if(taskContainer) {
        delete taskContainer;
        taskContainer = nullptr;
        taskItems.clear();
    }

    // 任务数据：[ID, 标题, 链接, 奖励, 是否游戏任务, 游戏ID(1=接食物,2=翻牌)]
    QVector<QVector<QString>> taskData = {
        // 普通学习任务
        {"1", "完成一道BFS题目", "https://www.example.com/bfs", "1", "0", "0"},
        {"2", "完成一道DFS题目", "https://www.example.com/dfs", "1", "0", "0"},
        {"3", "学习栈的应用", "https://www.example.com/stack", "1", "0", "0"},
        {"4", "学习队列的应用", "https://www.example.com/queue", "1", "0", "0"},
        {"5", "完成一道排序题", "https://www.example.com/sort", "2", "0", "0"},
        {"6", "完成一道动态规划", "https://www.example.com/dp", "2", "0", "0"},

        // 游戏任务（橙色按钮）
        {"101", "接嘿咻获得70分", "", "1", "1", "1"},      // 游戏ID=1
        {"102", "翻记忆牌20秒以内", "", "1", "1", "2"}      // 游戏ID=2
    };

    QSet<int> completed = StarManager::instance()->getCompletedTasks();
    qDebug() << "已完成任务:" << completed;

    taskContainer = new QWidget(this);
    taskContainer->setGeometry(100, 100, 600, 600);

    QVBoxLayout *layout = new QVBoxLayout(taskContainer);
    layout->setSpacing(10);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setAlignment(Qt::AlignTop);

    int addedCount = 0;
    for(const auto &data : taskData) {
        int id = data[0].toInt();

        if(completed.contains(id)) {
            continue;
        }

        bool isGame = (data[4] == "1");
        int gId = data[5].toInt();

        TaskItem *item = new TaskItem(id, data[1], data[2], data[3], isGame, gId, taskContainer);

        connect(item, &TaskItem::taskClicked, this, &list::onTaskClicked);

        layout->addWidget(item);
        taskItems.append(item);
        addedCount++;
    }

    if(addedCount == 0) {
        QLabel *emptyLabel = new QLabel("🎉 今日任务全部完成！明天再来吧~", taskContainer);
        emptyLabel->setFont(QFont("Microsoft YaHei", 18));
        emptyLabel->setStyleSheet("color: white;");
        emptyLabel->setAlignment(Qt::AlignCenter);
        layout->addWidget(emptyLabel);
    }

    taskContainer->setLayout(layout);
    taskContainer->show();

    qDebug() << "添加了" << addedCount << "个任务";
}

void list::onTaskClicked(int taskId, QString title, QString url, bool isGame, int gameId)
{
    qDebug() << "点击任务:" << taskId << "是否游戏:" << isGame << "游戏ID:" << gameId;

    currentTaskId = taskId;
    currentIsGame = isGame;

    if(isGame) {
        // 游戏任务：直接跳转游戏
        if(gameId == 1 && catchGameScene) {
            emit gotoCatchGame();  // 通知主窗口跳转
        } else if(gameId == 2 && memoryGameScene) {
            emit gotoMemoryGame();
        }
    } else {
        // 普通任务：打开链接
        QDesktopServices::openUrl(QUrl(url));

        // 显示确认按钮
        confirmBtn->setText(QString("我完成了 \"%1\"！ +★").arg(title));
        confirmBtn->show();
        confirmBtn->raise();
    }
}

void list::completeCurrentTask()
{
    if(currentTaskId < 0) return;

    StarManager::instance()->addStars(1);
    StarManager::instance()->completeTask(currentTaskId);

    confirmBtn->hide();
    currentTaskId = -1;

    QMessageBox::information(this, "恭喜！", "任务完成！获得 1 颗星星！");
    loadTasks();
}

void list::updateStarsDisplay()
{
    int stars = StarManager::instance()->getStars();
    starsLabel->setText(QString("★ %1").arg(stars));
    starsLabel->setFont(QFont("Microsoft YaHei", 18, QFont::Bold));
    starsLabel->setStyleSheet(
        "color: #FFD700; "
        "background-color: rgba(0,0,0,0.6); "
        "border-radius: 20px; "
        "padding: 5px 15px;"
        );
    starsLabel->setAlignment(Qt::AlignCenter);
}

void list::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    QPixmap pix;
    pix.load(":/res/background.gif");
    painter.drawPixmap(0, 0, width(), height(), pix);

    painter.setPen(Qt::white);
    painter.setFont(QFont("Microsoft YaHei", 24, QFont::Bold));
    painter.drawText(0, 60, 800, 40, Qt::AlignCenter, "今日任务");
}
