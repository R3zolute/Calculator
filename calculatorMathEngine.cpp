#include "calculator.h"

void Calculator::append_digit(int digit)
{
    if (!is_answer_given)
    {
        entered_number = entered_number * 10 + digit;
        display->setText(QString::number(entered_number));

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
