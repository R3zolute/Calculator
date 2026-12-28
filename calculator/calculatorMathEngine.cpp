#include "calculator.h"
#include <iostream>

void Calculator::append_digit(QChar digit)
{
    if (!is_answer_given)
    {
        entered_number = entered_number + digit;
        display->setText(entered_number);

        is_answer_given = false;
        is_operation_defined = false;
        std::cout << memorized_number << " " << entered_number.toDouble() << std::endl;
    }
}

void Calculator::operate(QChar chosen_operation)
{
    if (!is_answer_given)
    {
        if (operation == '+')
        {
            memorized_number += entered_number.toDouble();
        }
        else if (operation == '-')
        {
            memorized_number -= entered_number.toDouble();
        }
    }
    else
    {
        memorized_number = answer;
    }

    entered_number = "";
    std::cout << memorized_number << " " << entered_number.toDouble() << std::endl;
    operation = chosen_operation;
    is_answer_given = false;
    is_operation_defined = true;
}

void Calculator::equalize()
{
    if (!is_answer_given)
    {
        if (operation == '+')
        {
            answer = memorized_number + entered_number.toDouble();
        }
        else if (operation == '-')
        {
            answer = memorized_number - entered_number.toDouble();
        }
        std::cout << memorized_number << " " << entered_number.toDouble() << std::endl;
        std::cout << answer << std::endl;
        display->setText(QString::number(answer));
        entered_number = QString::number(answer);
        is_answer_given = true;
        is_operation_defined = true;
    }
}

void Calculator::clear_buffer()
{
    entered_number = "";
    memorized_number = 0.0;
    operation = '+';
    is_operation_defined = false;  //If operation is defined, we'll clear the display.
    answer = 0.0;
    is_answer_given = false;
    display->setText(entered_number);
}

void Calculator::delete_digit()
{
    if (entered_number.length() > 1)
    {
        entered_number = entered_number.left(entered_number.size() - 1);
        display->setText(entered_number);
    }
    else
    {
        entered_number = "";
        display->setText(entered_number);
    }
    std::cout << memorized_number << " " << entered_number.toDouble() << std::endl;
}
