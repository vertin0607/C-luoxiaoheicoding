#include "code.h"
#include<QPainter>
#include"mypushbutton.h"
#include"TextPushButton.h"
#include<qDebug>
#include<QTimer>
#include<QDesktopServices>
#include<QUrl>

code::code(QWidget *parent)
    : QMainWindow{parent}
{
    this->setFixedSize(800,800);
    this->setWindowIcon(QPixmap(":/res/game.png"));
    this->setWindowTitle("开始编程！");

    // 设置窗口背景色（可选）
    this->setStyleSheet("background-color: #2196F3;");  // 蓝色背景







    // ========== 批量创建透明文字按钮 ==========

    QVector<QVector<QString>> algoData = {
        // 基础数据结构
        {"数组", "https://leetcode.cn/problem-list/array/"},
        {"链表", "https://leetcode.cn/problem-list/linked-list/"},
        {"栈", "https://leetcode.cn/problem-list/stack/"},
        {"队列", "https://leetcode.cn/problem-list/queue/"},

        // 树与图
        {"二叉树", "https://leetcode.cn/problem-list/binary-tree/"},
        {"图论", "https://leetcode.cn/problem-list/graph/"},
        {"堆", "https://leetcode.cn/problem-list/heap-priority-queue/"},
        {"哈希", "https://leetcode.cn/problem-list/hash-table/"},

        // 基础算法
        {"排序", "https://leetcode.cn/problem-list/sorting/"},
        {"查找", "https://leetcode.cn/problem-list/binary-search/"},
        {"递归", "https://leetcode.cn/problem-list/recursion/"},
        {"分治", "https://leetcode.cn/problem-list/divide-and-conquer/"},

        // 高级算法
        {"贪心", "https://leetcode.cn/problem-list/greedy/"},
        {"DP", "https://leetcode.cn/problem-list/dynamic-programming/"},
        {"回溯", "https://leetcode.cn/problem-list/backtracking/"},
        {"BFS", "https://leetcode.cn/problem-list/breadth-first-search/"},

        // 图算法
        {"DFS", "https://leetcode.cn/problem-list/depth-first-search/"},
        {"最短路径", "https://leetcode.cn/problem-list/shortest-path/"},
        {"并查集", "https://leetcode.cn/problem-list/union-find/"},
        {"拓扑", "https://leetcode.cn/problem-list/topological-sort/"}
    };

    // 网格布局
    int startX = 100;
    int startY = 100;
    int btnWidth = 120;
    int btnHeight = 60;
    int spacingX = 40;
    int spacingY = 40;
    int cols = 4;

    for(int i = 0; i < algoData.size(); i++) {
        int row = i / cols;
        int col = i % cols;

        int x = startX + col * (btnWidth + spacingX);
        int y = startY + row * (btnHeight + spacingY);

        // ========== 创建透明按钮 ==========
        // 传入空图片路径，按钮完全透明
        TextPushButton *btn = new TextPushButton("", algoData[i][0], "", this);

        // 手动设置按钮大小（因为没有图片了）
        btn->setFixedSize(btnWidth, btnHeight);
        btn->move(x, y);
        btn->setTargetUrl(algoData[i][1]);

        // 设置按钮样式：圆角矩形 + 悬停效果
        btn->setStyleSheet(
            "QPushButton {"
            "   background-color: #5B9BD5;"  // 亮蓝色 (Material Blue)
            "   color: black;"               // 文字黑色
            "   border: none;"
            "   border-radius: 8px;"
            "}"
            "QPushButton:hover {"
            "   background-color: #1976D2;"  // 悬停时深蓝一点
            "}"
            "QPushButton:pressed {"
            "   background-color: #0D47A1;"  // 按下时更深
            "}"
            );

        // 文字样式
        if(algoData[i][0] == "BFS" || algoData[i][0] == "DFS") {
            btn->setTextStyle("Microsoft YaHei", 18, Qt::white, true);
        } else {
            btn->setTextStyle("Microsoft YaHei", 16, Qt::white, true);
        }

        // 连接点击
        connect(btn, &TextPushButton::clicked, this, [=](){
            btn->zoom1();
            btn->zoom2();

            QTimer::singleShot(400, this, [=](){
                if(!btn->getTargetUrl().isEmpty()) {
                    QDesktopServices::openUrl(QUrl(btn->getTargetUrl()));
                }
            });
        });
    }

    // ========== 返回按钮 ==========
    MyPushButton * backBtn = new MyPushButton(":/res/back.png");
    backBtn->setParent(this);
    backBtn->move(this->width()-backBtn->width(), this->height()-backBtn->height());

    connect(backBtn, &MyPushButton::clicked, [=](){
        backBtn->zoom1();
        backBtn->zoom2();
        QTimer::singleShot(500, this, [=](){
            emit this->codeBack();
        });
    });
}

void code::paintEvent(QPaintEvent *){
    // 不画背景图，保持窗口背景色
    // 或者画一个简单的纯色背景
    QPainter painter(this);
    painter.fillRect(this->rect(), QColor(245, 245, 245));  // 浅灰背景
}
