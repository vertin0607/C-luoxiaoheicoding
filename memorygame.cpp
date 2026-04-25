#include "memorygame.h"
#include "starmanager.h"
#include <QPainter>
#include <QRandomGenerator>
#include <QDebug>
#include <QMessageBox>

MemoryGame::MemoryGame(QWidget *parent)
    : QMainWindow{parent}
{
    setFixedSize(800, 800);
    setWindowIcon(QPixmap(":/res/game.png"));
    setWindowTitle("记忆翻牌");

    setupUI();
}

MemoryGame::~MemoryGame()
{
    if(elapsedTimer) delete elapsedTimer;
    if(gameTimer) delete gameTimer;
}

void MemoryGame::setupUI()
{
    // 返回按钮
    QPushButton *backBtn = new QPushButton("返回", this);
    backBtn->setGeometry(20, 20, 80, 40);
    backBtn->setFont(QFont("Microsoft YaHei", 12, QFont::Bold));
    backBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: #757575;"
        "   color: white;"
        "   border-radius: 8px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #616161;"
        "}"
        );
    connect(backBtn, &QPushButton::clicked, [=](){
        emit memoryGameBack();
    });

    // 计时器标签
    timerLabel = new QLabel("用时: 0.0秒", this);
    timerLabel->setGeometry(600, 20, 180, 40);
    timerLabel->setFont(QFont("Microsoft YaHei", 14, QFont::Bold));
    timerLabel->setStyleSheet(
        "color: #FFD700; "
        "background-color: rgba(0,0,0,0.6); "
        "border-radius: 8px; "
        "padding: 5px;"
        );
    timerLabel->setAlignment(Qt::AlignCenter);
    timerLabel->hide();

    // 进度标签
    progressLabel = new QLabel("找到: 0/8 对", this);
    progressLabel->setGeometry(250, 750, 300, 40);
    progressLabel->setFont(QFont("Microsoft YaHei", 14, QFont::Bold));
    progressLabel->setStyleSheet("color: white; background: transparent;");
    progressLabel->setAlignment(Qt::AlignCenter);
    progressLabel->hide();

    // ========== 开始按钮（保存为成员变量）==========
    startBtn = new QPushButton("开始游戏", this);
    startBtn->setGeometry(325, 350, 150, 60);
    startBtn->setFont(QFont("Microsoft YaHei", 16, QFont::Bold));
    startBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: #2196F3;"
        "   color: white;"
        "   border-radius: 10px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #1976D2;"
        "}"
        );

    connect(startBtn, &QPushButton::clicked, this, &MemoryGame::startGame);

    // 定时器
    showTimer = new QTimer(this);
    showTimer->setSingleShot(true);
    connect(showTimer, &QTimer::timeout, this, &MemoryGame::hideAllCards);

    checkTimer = new QTimer(this);
    checkTimer->setSingleShot(true);
    connect(checkTimer, &QTimer::timeout, this, &MemoryGame::checkMatch);

    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &MemoryGame::updateTimer);

    elapsedTimer = new QElapsedTimer();
}

void MemoryGame::startGame()
{
    qDebug() << "开始新游戏";

    // ========== 完全重置所有状态 ==========
    for(auto card : cards) {
        if(card) {
            card->hide();
            card->deleteLater();
        }
    }
    cards.clear();
    cardTypes.clear();
    isFlipped.clear();
    isMatched.clear();

    matchedPairs = 0;
    firstSelected = -1;
    secondSelected = -1;
    isChecking = false;
    isGameRunning = false;  // 先设为false，等翻牌结束再开始计时

    // 隐藏标签
    timerLabel->hide();
    progressLabel->hide();

    // 创建新牌
    createCards();
    shuffleCards();

    // 显示所有牌（亮牌3秒）
    for(auto card : cards) {
        card->show();
        card->raise();
    }
    showAllCards();

    // 3秒后翻回去，同时开始计时
    showTimer->start(3000);
}

void MemoryGame::hideAllCards()
{
    qDebug() << "3秒结束，翻回去，开始计时";

    // 翻回去
    for(int i = 0; i < 16; i++) {
        if(!isMatched[i]) {
            flipCard(i, false);
        }
    }

    // ========== 关键：此时才开始计时 ==========
    isGameRunning = true;
    elapsedTimer->restart();
    gameTimer->start(100);

    timerLabel->show();
    progressLabel->show();
    updateTimer();
}

void MemoryGame::updateTimer()
{
    if(!isGameRunning) return;

    double seconds = elapsedTimer->elapsed() / 1000.0;
    timerLabel->setText(QString("用时: %1秒").arg(seconds, 0, 'f', 1));
}

void MemoryGame::createCards()
{
    int totalWidth = COLS * CARD_WIDTH + (COLS - 1) * SPACING;
    int totalHeight = ROWS * CARD_HEIGHT + (ROWS - 1) * SPACING;
    int startX = (800 - totalWidth) / 2;
    int startY = 100;

    // 创建8对
    for(int i = 0; i < 8; i++) {
        cardTypes.append(i);
        cardTypes.append(i);
    }

    for(int i = 0; i < 16; i++) {
        QPushButton *card = new QPushButton(this);
        card->setFixedSize(CARD_WIDTH, CARD_HEIGHT);

        int row = i / COLS;
        int col = i % COLS;
        int x = startX + col * (CARD_WIDTH + SPACING);
        int y = startY + row * (CARD_HEIGHT + SPACING);

        card->move(x, y);
        card->setFlat(true);
        card->setFocusPolicy(Qt::NoFocus);

        // 牌背：蓝色
        card->setStyleSheet(
            "QPushButton {"
            "   background-color: #2196F3;"
            "   border: none;"
            "   border-radius: 10px;"
            "}"
            );

        card->show();
        card->raise();

        int index = i;
        connect(card, &QPushButton::clicked, [=](){
            onCardClicked(index);
        });

        cards.append(card);
        isFlipped.append(false);
        isMatched.append(false);
    }
}

void MemoryGame::shuffleCards()
{
    for(int i = cardTypes.size() - 1; i > 0; i--) {
        int j = QRandomGenerator::global()->bounded(i + 1);
        std::swap(cardTypes[i], cardTypes[j]);
    }
}

void MemoryGame::showAllCards()
{
    for(int i = 0; i < 16; i++) {
        flipCard(i, true);
    }
}

void MemoryGame::flipCard(int index, bool show)
{
    if(index < 0 || index >= cards.size()) return;
    if(isMatched[index]) return;

    QPushButton *card = cards[index];
    if(!card) return;

    isFlipped[index] = show;

    if(show) {
        int type = cardTypes[index];
        QString imgPath = cardImages[type];

        QPixmap pix(imgPath);
        if(!pix.isNull()) {
            QPixmap scaled = pix.scaled(CARD_WIDTH - 10, CARD_HEIGHT - 10,
                                        Qt::KeepAspectRatio,
                                        Qt::SmoothTransformation);
            card->setIcon(QIcon(scaled));
            card->setIconSize(QSize(CARD_WIDTH - 10, CARD_HEIGHT - 10));
        }

        card->setStyleSheet(
            "QPushButton {"
            "   background-color: white;"
            "   border: 3px solid #4CAF50;"
            "   border-radius: 10px;"
            "}"
            );
    } else {
        card->setIcon(QIcon());
        card->setStyleSheet(
            "QPushButton {"
            "   background-color: #2196F3;"
            "   border: none;"
            "   border-radius: 10px;"
            "}"
            );
    }
}

void MemoryGame::onCardClicked(int index)
{
    if(!isGameRunning) return;  // 亮牌期间不能点击
    if(isChecking) return;
    if(index >= isFlipped.size()) return;
    if(isFlipped[index]) return;
    if(isMatched[index]) return;

    flipCard(index, true);

    if(firstSelected == -1) {
        firstSelected = index;
    } else if(secondSelected == -1 && index != firstSelected) {
        secondSelected = index;
        isChecking = true;
        checkTimer->start(600);
    }
}

void MemoryGame::checkMatch()
{
    if(firstSelected < 0 || secondSelected < 0) {
        isChecking = false;
        return;
    }

    int type1 = cardTypes[firstSelected];
    int type2 = cardTypes[secondSelected];

    if(type1 == type2) {
        isMatched[firstSelected] = true;
        isMatched[secondSelected] = true;

        cards[firstSelected]->hide();
        cards[secondSelected]->hide();

        matchedPairs++;
        progressLabel->setText(QString("找到: %1/8 对").arg(matchedPairs));

        if(matchedPairs >= 8) {
            endGame(true);
        }
    } else {
        flipCard(firstSelected, false);
        flipCard(secondSelected, false);
    }

    firstSelected = -1;
    secondSelected = -1;
    isChecking = false;
}

void MemoryGame::endGame(bool win)
{
    isGameRunning = false;
    gameTimer->stop();
    showTimer->stop();
    checkTimer->stop();

    double finalTime = elapsedTimer->elapsed() / 1000.0;
    bool isFast = finalTime <= 20.0;
    QString timeStr = QString("%1秒").arg(finalTime, 0, 'f', 1);

    // 检查20秒任务
    if(isFast) {
        if(!StarManager::instance()->isTaskCompleted(102)) {
            StarManager::instance()->completeTask(102);
            StarManager::instance()->addStars(1);
        }
    }

    // 结算画面
    QWidget *resultWidget = new QWidget(this);
    resultWidget->setGeometry(200, 250, 400, 300);
    resultWidget->setStyleSheet(
        "background-color: white; "
        "border-radius: 20px; "
        "border: 3px solid #4CAF50;"
        );

    QLabel *titleLabel = new QLabel("🎉 恭喜通关！", resultWidget);
    titleLabel->setGeometry(0, 20, 400, 50);
    titleLabel->setFont(QFont("Microsoft YaHei", 24, QFont::Bold));
    titleLabel->setStyleSheet("color: #4CAF50; background: transparent;");
    titleLabel->setAlignment(Qt::AlignCenter);

    QLabel *timeLabel = new QLabel(QString("用时: %1").arg(timeStr), resultWidget);
    timeLabel->setGeometry(0, 80, 400, 40);
    timeLabel->setFont(QFont("Microsoft YaHei", 18));
    timeLabel->setAlignment(Qt::AlignCenter);

    QString challengeText;
    if(isFast) {
        challengeText = "⭐ 20秒挑战成功！获得星星！";
    } else {
        challengeText = "未达成20秒挑战（用时" + timeStr + "）";
    }

    QLabel *challengeLabel = new QLabel(challengeText, resultWidget);
    challengeLabel->setGeometry(20, 130, 360, 60);
    challengeLabel->setFont(QFont("Microsoft YaHei", 14, QFont::Bold));
    challengeLabel->setStyleSheet(isFast ? "color: #FFD700;" : "color: #999;");
    challengeLabel->setAlignment(Qt::AlignCenter);
    challengeLabel->setWordWrap(true);

    QPushButton *okBtn = new QPushButton("确定", resultWidget);
    okBtn->setGeometry(150, 220, 100, 40);
    okBtn->setFont(QFont("Microsoft YaHei", 14, QFont::Bold));
    okBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: #4CAF50;"
        "   color: white;"
        "   border-radius: 8px;"
        "}"
        );

    connect(okBtn, &QPushButton::clicked, [=](){
        delete resultWidget;
        // ========== 显示开始按钮，可以重新开始 ==========
        startBtn->show();
    });

    resultWidget->show();
    resultWidget->raise();

    timerLabel->hide();
    progressLabel->hide();
}

void MemoryGame::paintEvent(QPaintEvent *)
{
    QPainter painter(this);

    // 用 background.gif
    QPixmap pix;
    if(pix.load(":/res/background.gif")) {
        painter.drawPixmap(0, 0, width(), height(), pix);
    } else {
        painter.fillRect(rect(), QColor(30, 30, 30));
    }

    // 标题背景条
    painter.fillRect(0, 0, 800, 70, QColor(0, 0, 0, 100));

    // 标题
    painter.setPen(Qt::white);
    painter.setFont(QFont("Microsoft YaHei", 20, QFont::Bold));
    painter.drawText(0, 15, 800, 40, Qt::AlignCenter, "记忆翻牌 - 找出相同的图案");

    // 副标题
    painter.setFont(QFont("Microsoft YaHei", 12));
    painter.setPen(QColor(200, 200, 200));
    painter.drawText(0, 55, 800, 20, Qt::AlignCenter, "20秒内完成可获得星星！");
}

void MemoryGame::closeEvent(QCloseEvent *event)
{
    isGameRunning = false;
    if(gameTimer) gameTimer->stop();
    if(showTimer) showTimer->stop();
    if(checkTimer) checkTimer->stop();
    event->accept();
}
