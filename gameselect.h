#ifndef GAMESELECT_H
#define GAMESELECT_H

#include <QMainWindow>
#include "catchgame.h"
#include "memorygame.h"

class GameSelect : public QMainWindow
{
    Q_OBJECT
public:
    explicit GameSelect(QWidget *parent = nullptr);
    ~GameSelect();
    void paintEvent(QPaintEvent *);

    CatchGame * catchGameScene = NULL;
    MemoryGame * memoryGameScene = NULL;

signals:
    void gameSelectBack();

private:
    void setupUI();
    void createGameButton(const QString &name, int x, int y, int gameId);

    QWidget *buttonContainer = nullptr;
};

#endif // GAMESELECT_H
