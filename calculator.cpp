#include "calculator.h"

#include <QLineEdit>
#include <QWidget>
#include <QGridLayout>
#include <QString>
#include <QChar>
#include <QPushButton>
#include <qpushbutton.h>
#include <qsizepolicy.h>
#include <vector>

Calculator::Calculator(QWidget* parent) : QWidget(parent)
{
    setWindowTitle("Calculator");
    setMinimumSize(250, 400);
    draw_interface();
    clear_buffer();
}

void Calculator::draw_interface()
{
    QGridLayout* layout = new QGridLayout(this);

    display = new QLineEdit("", this);
    display->setReadOnly(true);

    std::vector<QChar> keyboard = {
                       '<',
        '7', '8', '9', '+',
        '4', '5', '6', '-',
        '1', '2', '3', '=',
        'C', '0'
    };

    QPushButton* button;
    int row = 1, column = 0;
    for (int i = 0; i < keyboard.size(); i++)
    {
        button = new QPushButton(keyboard[i], this);
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        if (keyboard[i] == '<')
        {
            button->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
            row = 0;  column = 4;
            QObject::connect(button, &QPushButton::clicked, this, [this]()
            {
                delete_digit();
            });
        }

        else if (keyboard[i] == '+' || keyboard[i] == '-')
        {
            row = i / 6 + 1;  column = 4;
            QObject::connect(button, &QPushButton::clicked, this, [this, chosen_operation = keyboard[i]]()
            {
                operate(chosen_operation);
            });
        }

        else if (keyboard[i] == '=')
        {
            row = 3;  column = 4;
            QObject::connect(button, &QPushButton::clicked, this, [this]()
            {
                equalize();
            });
        }

        else if (keyboard[i] == 'C')
        {
            row = 4;  column = 0;
            QObject::connect(button, &QPushButton::clicked, this, [this]()
            {
                clear_buffer();
            });
        }

        else
        {
            if (keyboard[i] == '0')
            {
                row = 4;  column = 1;
            }
            else
            {
                row = 3 - (keyboard[i].digitValue() - 1) / 3;  column = (keyboard[i].digitValue() - 1) % 3;
            }
            QObject::connect(button, &QPushButton::clicked, this, [this, digit = keyboard[i]]()
            {
                append_digit(digit.digitValue());
            });
        }

        layout->addWidget(button, row, column);
    }

    layout->addWidget(display, 0, 0, 1, 3);
}

void Calculator::append_digit(int digit)
{
    if (!is_answer_given)
    {
        entered_number = entered_number * 10 + digit;
        display->setText(QString::number(entered_number));
        if (is_operation_defined == true)
        {
            display->setText(QString::number(entered_number));
        }

        is_answer_given = false;
        is_operation_defined = false;
    }
}

void Calculator::operate(QChar chosen_operation)
{
    if (!is_answer_given)
    {
        if (operation == '+')
        {
            memorized_number += entered_number;
        }
        else if (operation == '-')
        {
            memorized_number -= entered_number;
        }
    }

    entered_number = 0.0;
    operation = chosen_operation;
    is_answer_given = false;
    is_operation_defined = true;
}

void Calculator::equalize()
{
    if (operation == '+')
    {
        answer = memorized_number + entered_number;
    }
    else if (operation == '-')
    {
        answer = memorized_number - entered_number;
    }
    display->setText(QString::number(answer));
    memorized_number = answer;
    is_answer_given = true;
    is_operation_defined = true;
}

void Calculator::clear_buffer()
{
    entered_number = 0.0;
    memorized_number = 0.0;
    operation = '+';
    is_operation_defined = false;  //If operation is defined, we'll clear the display.
    answer = 0.0;
    is_answer_given = false;
    display->setText(QString::number(entered_number));
}

void Calculator::delete_digit()
{
    if (QString::number(entered_number).length() > 1)
    {
        entered_number = QString::number(entered_number).left(QString::number(entered_number).size() - 1).toDouble();
        display->setText(QString::number(entered_number));
    }
    else
    {
        entered_number = 0.0;
        display->setText(QString::number(entered_number));
    }
}
