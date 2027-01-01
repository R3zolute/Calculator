#pragma once

#include <QLineEdit>
#include <QString>
#include <QChar>
#include <QWidget>
#include <qtmetamacros.h>
#include <vector>

class Calculator : public QWidget
{
    Q_OBJECT
public:
    explicit Calculator(QWidget* parent = nullptr);
private:
    QLineEdit* display;
    QString entered_number;
    std::vector<QString> problem_stack;
    QChar operation;
    bool is_operator_defined;  //If operation is defined, we'll clear the display.
    double answer;
    bool is_answer_given;

    void draw_interface();
    void append_digit(QChar digit);
    void operate(QChar operation);
    QString equalize();
    void delete_digit();
    void clear_buffer();
    int define_operator_priority(QChar operation);
};
