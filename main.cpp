#include <QApplication>
#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

class RectCanvas : public QWidget {
private:
    QPoint rectCenter;
    const int rectWidth = 100;
    const int rectHeight = 60;
    const QString fileName = "rect_pos.txt";

public:
    RectCanvas(QWidget *parent = nullptr) : QWidget(parent) {
        setMinimumSize(500, 350);
        rectCenter = QPoint(250, 175);
    }

    void saveToFile() {
        QFile file(fileName);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out << rectCenter.x() << " " << rectCenter.y();
            file.close();
            QMessageBox::information(this, "Сохранение", "Координаты прямоугольника сохранены в файл!");
        } else {
            QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл для записи.");
        }
    }

    void loadFromFile() {
        QFile file(fileName);
        if (!file.exists()) {
            QMessageBox::warning(this, "Ошибка", "Файл сохранения пока не найден! Сначала нажмите «Сохранить».");
            return;
        }
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            int x = 0, y = 0;
            in >> x >> y;
            file.close();
            rectCenter = QPoint(x, y);
            update();
        } else {
            QMessageBox::warning(this, "Ошибка", "Не удалось прочитать файл.");
        }
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillRect(rect(), Qt::white);

        painter.setPen(QPen(Qt::darkBlue, 2));
        painter.setBrush(QColor(100, 160, 255));

        int topLeftX = rectCenter.x() - rectWidth / 2;
        int topLeftY = rectCenter.y() - rectHeight / 2;
        painter.drawRect(topLeftX, topLeftY, rectWidth, rectHeight);
    }

    void mousePressEvent(QMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            rectCenter = event->pos();
            update();
        }
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Перемещение и сохранение прямоугольника");

    RectCanvas *canvas = new RectCanvas();

    QPushButton *btnSave = new QPushButton("Сохранить");
    QPushButton *btnLoad = new QPushButton("Загрузить");

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addWidget(btnSave);
    btnLayout->addWidget(btnLoad);

    QVBoxLayout *mainLayout = new QVBoxLayout(&window);
    mainLayout->addLayout(btnLayout);
    mainLayout->addWidget(canvas);

    QObject::connect(btnSave, &QPushButton::clicked, canvas, &RectCanvas::saveToFile);
    QObject::connect(btnLoad, &QPushButton::clicked, canvas, &RectCanvas::loadFromFile);

    window.show();
    return app.exec();
}
