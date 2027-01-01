#include "calculator.h"
#include <qobject.h>

void Calculator::append_digit(QChar digit)
{
    if (!is_answer_given)
    {
        entered_number = entered_number + digit;
        display->setText(entered_number);

        is_answer_given = false;
        is_operator_defined = false;
    }
}

int insert_position = 0;
int max_operator_priority = -1;
void Calculator::operate(QChar chosen_operator)
{
    problem_stack.insert(problem_stack.begin() + insert_position, entered_number);
    insert_position++;
    max_operator_priority = std::max(max_operator_priority, define_operator_priority(chosen_operator));
    if (max_operator_priority > define_operator_priority(chosen_operator))
    {
        problem_stack.erase(problem_stack.begin() + insert_position);
        insert_position = problem_stack.size();
        problem_stack.insert(problem_stack.begin(), chosen_operator);
    }

    is_answer_given = false;
    is_operator_defined = true;
}

QString Calculator::equalize()
{

}

void Calculator::clear_buffer()
{

}

void Calculator::delete_digit()
{

}

int Calculator::define_operator_priority(QChar operation)
{
    if (operation == "+" || operation == "-")
    {
        return 1;
    }
    else if (operation == "*" || operation == "/")
    {
        return 2;
    }
    else
    {
        return -1;
    }
}
