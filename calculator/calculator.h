#pragma once

#include <QLineEdit>
#include <QString>
#include <QChar>
#include <QWidget>
#include <qtmetamacros.h>

class Calculator : public QWidget
{
    Q_OBJECT
public:
    explicit Calculator(QWidget* parent = nullptr);
private:
    QLineEdit* display;
    QString entered_number;
    double memorized_number;
    QChar operation;
    bool is_operation_defined;  //If operation is defined, we'll clear the display.
    double answer;
    bool is_answer_given;

    void draw_interface();
    void operate(QChar operation);
    void append_digit(QChar digit);
    void delete_digit();
    void equalize();
    void clear_buffer();
};
