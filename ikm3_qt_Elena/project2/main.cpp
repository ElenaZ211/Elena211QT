#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QRadioButton>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QColorDialog>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QWidget w;
    w.setWindowTitle("Beauty Quiz");
    w.resize(400, 450);
    w.setStyleSheet("background-color: #FFF5F7;");

    QVBoxLayout v(&w);
    v.setContentsMargins(40, 40, 40, 40);
    v.setSpacing(15);

    QLabel l1("Ո՞ր կոսմետիկ միջոցն է օգտագործվում դեմքին թարմ երանգ և փայլ հաղորդելու համար:");
    l1.setStyleSheet("color: #C2185B; font-family: 'Segoe UI'; font-size: 16px; font-weight: bold;");
    l1.setWordWrap(true);

    QString rbStyle = "QRadioButton { color: #880E4F; font-size: 14px; font-weight: 500; } "
                      "QRadioButton::indicator { width: 18px; height: 18px; border-radius: 9px; border: 2px solid #F48FB1; } "
                      "QRadioButton::indicator:checked { background-color: #F06292; border: 2px solid #C2185B; }";

    QRadioButton rb1("Տուշ (Mascara)");
    QRadioButton rb2("Հայլայթեր (Highlighter)");
    QRadioButton rb3("Լաք (Nail Polish)");

    rb1.setStyleSheet(rbStyle);
    rb2.setStyleSheet(rbStyle);
    rb3.setStyleSheet(rbStyle);

    QPushButton btn("Ստուգել պատասխանը");
    btn.setCursor(Qt::PointingHandCursor);
    btn.setStyleSheet("QPushButton { background-color: #F06292; color: white; border-radius: 20px; padding: 12px; font-size: 14px; font-weight: bold; }"
                      "QPushButton:hover { background-color: #EC407A; border: 1px solid #C2185B; }"
                      "QPushButton:pressed { background-color: #D81B60; }");

    QPushButton colorBtn("Ընտրել ֆոնի երանգը");
    colorBtn.setCursor(Qt::PointingHandCursor);
    colorBtn.setStyleSheet("QPushButton { background-color: #FCE4EC; color: #AD1457; border: 1px solid #F48FB1; border-radius: 20px; padding: 10px; }"
                           "QPushButton:hover { background-color: #F8BBD0; }");

    v.addWidget(&l1);
    v.addWidget(&rb1);
    v.addWidget(&rb2);
    v.addWidget(&rb3);
    v.addSpacing(20);
    v.addWidget(&btn);
    v.addWidget(&colorBtn);
    v.addStretch();

    QObject::connect(&btn, &QPushButton::clicked, [&]() {
        if (rb2.isChecked()) {
            QMessageBox::information(&w, "Beauty Result", "Ճիշտ է։)");
        } else {
            QMessageBox::warning(&w, "Beauty Result", "Սխալ է։(");
        }
    });

    QObject::connect(&colorBtn, &QPushButton::clicked, [&]() {
        QColor c = QColorDialog::getColor(QColor("#F06292"), &w, "Ընտրիր քո սիրելի գույնը");
        if (c.isValid()) {
            w.setStyleSheet("background-color: " + c.name() + ";");
        }
    });

    w.show();
    return a.exec();
}
