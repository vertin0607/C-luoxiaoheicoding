#ifndef TASKITEM_H
#define TASKITEM_H

#include <QPushButton>

class TaskItem : public QPushButton
{
    Q_OBJECT
public:
    TaskItem(int id, QString title, QString url, QString reward,
             bool isGameTask = false, int gameId = 0, QWidget *parent = nullptr);

    int getId() const { return taskId; }
    QString getUrl() const { return taskUrl; }
    QString getTitle() const { return taskTitle; }
    bool isGame() const { return isGameTask; }
    int getGameId() const { return gameId; }

signals:
    void taskClicked(int id, QString title, QString url, bool isGame, int gameId);

private:
    int taskId;
    QString taskTitle;
    QString taskUrl;
    QString taskReward;
    bool isGameTask;
    int gameId;
};

#endif // TASKITEM_H
