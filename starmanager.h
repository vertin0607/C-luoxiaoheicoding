#ifndef STARMANAGER_H
#define STARMANAGER_H

#include <QObject>
#include <QSettings>
#include <QDate>
#include <QSet>

class StarManager : public QObject
{
    Q_OBJECT
public:
    // 在 StarManager 类里添加
    // 任务ID常量
    static const int TASK_CATCH_70 = 101;   // 接食物70分
    static const int TASK_MEMORY_20 = 102;   // 翻牌20秒

    // 检查任务是否可完成
    bool canCompleteTask(int taskId) const;
    void tryCompleteTask(int taskId, int condition);
    static StarManager* instance();  // 单例获取

    // 星星操作
    int getStars() const;
    void addStars(int count);
    bool spendStars(int count);  // 消费成功返回true，不够返回false

    // 任务操作
    QSet<int> getCompletedTasks() const;  // 获取今日已完成任务ID
    void completeTask(int taskId);        // 完成任务
    bool isTaskCompleted(int taskId) const;

    // 每日检查
    void checkDailyReset();

signals:
    void starsChanged(int newCount);  // 星星变化信号

private:
    explicit StarManager(QObject *parent = nullptr);
    ~StarManager();

    QSettings *settings;
    static StarManager *m_instance;

    void saveCompletedTasks(const QSet<int> &tasks);
};

#endif // STARMANAGER_H
