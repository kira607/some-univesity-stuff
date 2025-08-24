#include "gen_tasks_notations.h"
#include "generate_expression.h"
#include "generate_answer.h"

string GenTasksNotations(int number_of_variant, ofstream &answers)
{
    stringstream result;
    Expression tmp_expression;
    ExpressionType type_to_gen;

    ///Задание #4/////////////////////////////////////////////////////////////////////////////
    type_to_gen = ExpressionType::direct;

    result << "Задание 4\n";
    result << "Вычислите выражение, записанное в ";
    result << "прямой";
    result << " польской нотации.\nЕсли нужно, ответ округлите до двух знаков после запятой.\n\n";

    tmp_expression.reset();
    tmp_expression.set(generateExpression(Rand(5,4)));
    tmp_expression.setType();
    tmp_expression.convert(type_to_gen);
    result << tmp_expression.getString();

    answers << "Задание 4\n\n";
    answers << generateAnswer(tmp_expression, 1, type_to_gen);

    ///Задание #5/////////////////////////////////////////////////////////////////////////////
    type_to_gen = ExpressionType::reverse;

    result << "\n\nЗадание 5\n";
    result << "Вычислите выражение, записанное в ";
    result << "обратной";
    result << " польской нотации.\nЕсли нужно, ответ округлите до двух знаков после запятой.\n\n";

    tmp_expression.reset();
    tmp_expression.set(generateExpression(Rand(5,4)));
    tmp_expression.setType();
    tmp_expression.convert(type_to_gen);
    result << tmp_expression.getString();

    answers << "\n\nЗадание 5\n\n";
    answers << generateAnswer(tmp_expression, 1, type_to_gen);

    ///Задание #6/////////////////////////////////////////////////////////////////////////////
    type_to_gen = ExpressionType::direct;
    result << "\n\nЗадание 6\n";
    result << "Перепишите выражение в ";
    result << "прямой";
    result << " польской нотации.\n\n";

    tmp_expression.reset();
    tmp_expression.set(generateExpression(Rand(5,4)));
    tmp_expression.setType();
    result << tmp_expression.getString();

    answers << "\n\nЗадание 6\n\n";
    answers << generateAnswer(tmp_expression, 2, type_to_gen);

    ///Задание #7/////////////////////////////////////////////////////////////////////////////
    type_to_gen = ExpressionType::reverse;
    result << "\n\nЗадание 7\n";
    result << "Перепишите выражение в ";
    result << "обратной";
    result << " польской нотации.\n\n";

    tmp_expression.reset();
    tmp_expression.set(generateExpression(Rand(5,4)));
    tmp_expression.setType();
    result << tmp_expression.getString();

    answers << "\n\nЗадание 7\n\n";
    answers << generateAnswer(tmp_expression, 2, type_to_gen);

    return result.str();
}



