#include "taskitem.h"

TaskItem::TaskItem(int id, QString title, QString url, QString reward,
                   bool isGame, int gId, QWidget *parent)
    : QPushButton(parent), taskId(id), taskTitle(title), taskUrl(url),
    taskReward(reward), isGameTask(isGame), gameId(gId)
{
    setFixedSize(560, 50);

    // 游戏任务用不同颜色区分
    QString btnColor = isGame ? "#FF9800" : "#4CAF50";  // 橙色=游戏任务，绿色=普通任务

    setText(QString("%1  (+%2★)").arg(title).arg(reward));
    setFont(QFont("Microsoft YaHei", 12));

    setStyleSheet(QString(
                      "QPushButton {"
                      "   background-color: %1;"
                      "   color: white;"
                      "   border-radius: 8px;"
                      "   text-align: left;"
                      "   padding-left: 15px;"
                      "}"
                      "QPushButton:hover {"
                      "   background-color: %2;"
                      "}"
                      ).arg(btnColor).arg(isGame ? "#F57C00" : "#45a049"));

    connect(this, &QPushButton::clicked, [=](){
        emit taskClicked(taskId, taskTitle, taskUrl, isGameTask, gameId);
    });
}
