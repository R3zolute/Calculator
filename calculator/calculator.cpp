#include "calculator.h"
#include "calculatorMathEngine.cpp"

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
        'C', '0', '.'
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
            else if (keyboard[i] == '.')
            {
                row = 4;  column = 2;
            }
            else
            {
                row = 3 - (keyboard[i].digitValue() - 1) / 3;  column = (keyboard[i].digitValue() - 1) % 3;
            }
            QObject::connect(button, &QPushButton::clicked, this, [this, digit = keyboard[i]]()
            {
                append_digit(digit);
            });
        }

        layout->addWidget(button, row, column);
    }

    layout->addWidget(display, 0, 0, 1, 3);
}
