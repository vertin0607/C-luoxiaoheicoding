#ifndef TEXTPUSHBUTTON_H
#define TEXTPUSHBUTTON_H

#include "mypushbutton.h"

class TextPushButton : public MyPushButton
{
    Q_OBJECT
public:
    explicit TextPushButton(QString normalImg, QString text, QString pressImg = "", QWidget *parent = nullptr);

    void setButtonText(QString text);
    void setTextStyle(QString fontFamily, int fontSize, QColor color, bool bold = true);
    void setTargetUrl(QString url);
    QString getTargetUrl() const { return targetUrl; }

private:
    QString targetUrl;
};

#endif // TEXTPUSHBUTTON_H
