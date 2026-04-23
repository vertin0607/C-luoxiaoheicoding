#include "starmanager.h"

StarManager* StarManager::m_instance = nullptr;

StarManager* StarManager::instance()
{
    if(!m_instance) {
        m_instance = new StarManager();
    }
    return m_instance;
}

StarManager::StarManager(QObject *parent) : QObject(parent)
{
    settings = new QSettings("YourApp", "LuoXiaoHei", this);
    checkDailyReset();  // 启动时检查日期
}

StarManager::~StarManager()
{
}

// ========== 星星操作 ==========
int StarManager::getStars() const
{
    return settings->value("stars", 0).toInt();
}

void StarManager::addStars(int count)
{
    int current = getStars();
    settings->setValue("stars", current + count);
    emit starsChanged(current + count);
}

bool StarManager::spendStars(int count)
{
    int current = getStars();
    if(current < count) return false;

    settings->setValue("stars", current - count);
    emit starsChanged(current - count);
    return true;
}

// ========== 任务操作 ==========
QSet<int> StarManager::getCompletedTasks() const
{
    QStringList list = settings->value("completedTasks").toString().split(",", Qt::SkipEmptyParts);
    QSet<int> result;
    for(const QString &s : list) {
        result.insert(s.toInt());
    }
    return result;
}

void StarManager::completeTask(int taskId)
{
    QSet<int> tasks = getCompletedTasks();
    tasks.insert(taskId);
    saveCompletedTasks(tasks);
}

bool StarManager::isTaskCompleted(int taskId) const
{
    return getCompletedTasks().contains(taskId);
}

void StarManager::saveCompletedTasks(const QSet<int> &tasks)
{
    QStringList list;
    for(int id : tasks) {
        list.append(QString::number(id));
    }
    settings->setValue("completedTasks", list.join(","));
}

// ========== 每日刷新 ==========
void StarManager::checkDailyReset()
{
    QString today = QDate::currentDate().toString("yyyy-MM-dd");
    QString lastDate = settings->value("lastDate").toString();

    if(today != lastDate) {
        // 新的一天，清空已完成任务
        settings->setValue("completedTasks", "");
        settings->setValue("lastDate", today);
        qDebug() << "新的一天，任务已刷新！";
    }
}
