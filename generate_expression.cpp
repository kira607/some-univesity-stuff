#include "generate_expression.h"

string generateExpression(int number_of_operands)
{
    char cached_operator = '0';
    string result;
    int operand;
    char operator_;
    for(int i = 0; i < number_of_operands-1; ++i)
    {

        if(cached_operator == '/') //предыдущий оператор
        {
            operand = Rand(1,4);
        }
        else if (cached_operator == '^')
        {
            operand = Rand(1,2); // 1 до 3
        }
        else
        {
            operand = Rand(-5,10); // -5 до 5
        }
        result.append(to_string(operand)+" "); // метод для добавления стрингов
        switch(Rand(0,4))
        {
            case 0: operator_ = '+'; break;
            case 1: operator_ = '-'; break;
            case 2: operator_ = '*'; break;
            case 3: operator_ = '/'; break;
            case 4: operator_ = '^'; break;
            default: throw runtime_error("Error: generateExpression(): Unexpected Rand() value");
        }
        cached_operator = operator_;
        result += operator_;
        result += " ";
    }
    operand = Rand(-5,10);
    result.append(to_string(operand));
    return result;
}