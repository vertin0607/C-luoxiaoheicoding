
#include <QPixmap>

PetMainWindow::PetMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::PetMainWindow)
{
    ui->setupUi(this);

    // 1. 加载并缩放图片（保持比例）
    QPixmap pixmap(":/resources/images/setting.jpg");
    QPixmap scaledPixmap = pixmap.scaled(100, 100, Qt::KeepAspectRatio);

    // 2. 设置QLabel的固定大小（与缩放后的图片匹配）
    ui->setting_label->setFixedSize(100, 100);

    // 3. 设置图片
    ui->setting_label->setPixmap(scaledPixmap);
}
