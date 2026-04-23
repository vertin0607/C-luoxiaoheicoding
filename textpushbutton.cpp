#include "TextPushButton.h"

TextPushButton::TextPushButton(QString normalImg, QString text, QString pressImg, QWidget *parent)
    : MyPushButton(normalImg, pressImg), targetUrl("")
{
    this->setParent(parent);
    this->setFixedSize(120, 60);

    // 设置按钮文字
    this->setText(text);

    // ========== 改成黑色文字 ==========
    setTextStyle("Microsoft YaHei", 16, Qt::black, true);  // Qt::black 或 QColor(0,0,0)

    // ========== 改成蓝色背景 ==========
    this->setStyleSheet(
        "QPushButton {"
        "   background-color: #2196F3;"  // 亮蓝色 (Material Blue)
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
}

void TextPushButton::setButtonText(QString text)
{
    this->setText(text);
}

void TextPushButton::setTextStyle(QString fontFamily, int fontSize, QColor color, bool bold)
{
    QFont font(fontFamily, fontSize);
    font.setBold(bold);
    this->setFont(font);

    // 设置文字颜色（通过 palette 或样式表）
    QString style = QString("color: %1;").arg(color.name());
    this->setStyleSheet(this->styleSheet() + style);
}

void TextPushButton::setTargetUrl(QString url)
{
    targetUrl = url;
}
