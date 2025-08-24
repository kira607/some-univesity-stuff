#include "generate_answer.h"

string generateAnswer(const Expression& expression, int task_number, ExpressionType type_to_gen)
{
    stringstream ss; // возможность класть в строчку все чтг угодно
    string s;
    stringstream answer;
    if(task_number == 1)
    {
        if(type_to_gen == ExpressionType::direct) // условие для прямой нотации - её вычисление
        {
            answer << "Решение:\n"
                      "Читаем выражение справа налево\n"
                      "Если встречаем операнд (число),\n"
                      "помещаем его в стек, если оператор - выполняем операцию.\n\n";
            vector<PartOfExpression> direct_stack;
            for(unsigned long i = expression.vec.size()-1; i != -1; --i)
            {
                if(expression.vec.at(i).type == PartType::operand) // встретили число
                {
                    ss << fixed << setprecision(2) << expression.vec.at(i).data.operand;
                    answer << "Встретили: (" + ss.str() + ")\n";
                    ss.str(string());
                    answer << "Помещаем в стек\n";
                    direct_stack.push_back(expression.vec.at(i));
                    answer << "Cтек: ";
                    for(const auto& part : direct_stack)
                    {
                        ss << fixed << setprecision(2) << part.data.operand;
                        answer << ss.str() + " ";
                        ss.str(string());
                    }
                    answer << "\n\n";
                }
                else if(expression.vec.at(i).type == PartType::operatorPT) // встретили знак
                {
                    answer << "Встретили: (" << expression.vec.at(i).data.operatorP << ")\n";
                    answer << "Выполняем операцию (";

                    char operator_ = expression.vec.at(i).data.operatorP;
                    double result = direct_stack.at(direct_stack.size()-1).data.operand;
                    ss << fixed << setprecision(2) << result;
                    answer << ss.str() + " ";
                    ss.str(string());
                    answer << operator_;
                    direct_stack.erase(direct_stack.end()-1);
                    switch (operator_)
                    {
                        case '+': result += direct_stack.at(direct_stack.size()-1).data.operand; break;
                        case '-': result -= direct_stack.at(direct_stack.size()-1).data.operand; break;
                        case '*': result *= direct_stack.at(direct_stack.size()-1).data.operand; break;
                        case '/': result /= direct_stack.at(direct_stack.size()-1).data.operand; break;
                        case '^': result = pow(result,direct_stack.at(direct_stack.size()-1).data.operand); break;
                        default: throw runtime_error("Error: generateAnswer(): Unexpected operator value"); ///
                    }
                    ss << fixed << setprecision(2) << direct_stack.at(direct_stack.size()-1).data.operand;
                    answer << " " + ss.str() + ") и помещаем результат в стек\n";
                    ss.str(string());
                    direct_stack.erase(direct_stack.end()-1);
                    PartOfExpression tmp;
                    tmp.type = PartType::operand;
                    tmp.data.operand = result;
                    direct_stack.push_back(tmp);

                    answer << "Cтек: ";
                    for(const auto& part : direct_stack)
                    {
                        ss << fixed << setprecision(2) << part.data.operand;
                        answer << ss.str() + " ";
                        ss.str(string());
                    }
                    answer << "\n\n";
                }
            }
            ss << fixed << setprecision(2) << direct_stack.at(0).data.operand;
            answer << "Ответ: " + ss.str() + " ";
            ss.str(string());
            return answer.str();
        }
        else // обратная нотация - её вычисление
        {
            answer << "Решение:\n"
                      "Читаем выражение слева направо\n"
                      "Если встречаем операнд (число),\n"
                      "помещаем его в стек, если оператор - выполняем операцию.\n\n";
            vector<PartOfExpression> reverse_stack;
            for (const auto& part : expression.vec)
            {
                if (part.type == PartType::operand) //встретили число
                {
                    ss << fixed << setprecision(2) << part.data.operand;
                    answer << "Встретили: (" + ss.str() + ")\n";
                    ss.str(string());
                    answer << "Помещаем в стек\n";
                    reverse_stack.push_back(part);
                    answer << "Cтек: ";
                    for(const auto& part_from_stack : reverse_stack) // вывод операндов из стека
                    {
                        ss << fixed << setprecision(2) << part_from_stack.data.operand;
                        answer << ss.str() + " ";
                        ss.str(string());
                    }
                    answer << "\n\n";
                }
                else if (part.type == PartType::operatorPT) // встретили знак
                {
                    double result = reverse_stack.at(reverse_stack.size()-1).data.operand;
                    reverse_stack.erase(reverse_stack.end()-1);
                    answer << "Встретили: (" << part.data.operatorP << ")\n";

                    answer << "Выполняем операцию (";
                    ss << fixed << setprecision(2) << reverse_stack.at(reverse_stack.size()-1).data.operand;
                    answer << ss.str() + " ";
                    ss.str(string());
                    answer << part.data.operatorP;
                    switch (part.data.operatorP)
                    {
                        case '+': reverse_stack.at(reverse_stack.size()-1).data.operand += result; break;
                        case '-': reverse_stack.at(reverse_stack.size()-1).data.operand -= result; break;
                        case '*': reverse_stack.at(reverse_stack.size()-1).data.operand *= result; break;
                        case '/': reverse_stack.at(reverse_stack.size()-1).data.operand /= result; break;
                        case '^': reverse_stack.at(reverse_stack.size()-1).data.operand  = pow(reverse_stack.at(reverse_stack.size()-1).data.operand,result);
                            break;
                        default: throw runtime_error("Error: Unexpected operator value");
                    }
                    ss << fixed << setprecision(2) << result;
                    answer << " " + ss.str();
                    ss.str(string());
                    answer << ") и помещаем результат в стек\n";

                    answer << "Cтек: ";
                    for(const auto& part_from_stack : reverse_stack)
                    {
                        ss << fixed << setprecision(2) << part_from_stack.data.operand;
                        answer << ss.str() + " ";
                        ss.str(string());
                    }
                    answer << "\n\n";
                }
            }
            ss << fixed << setprecision(2) << reverse_stack.at(0).data.operand;
            answer << "Ответ: " + ss.str() + " ";
            ss.str(string());
            return answer.str();
        }
    }
    else // преобразование в прямую нотацию
    {
        if(type_to_gen == ExpressionType::direct)
        {
            answer << "Решение:\n"
                      "Читаем выражение справа налево.\n"
                      "Операнды (числа) кладём в стек результата.\n"
                      "Операторы, в зависимости от их приоритета, либо кладём в стек операторов,\n"
                      "либо кладём в стек результата\n"
                      "В конце переворачиваем стек результата\n\n";
            vector<PartOfExpression> result;
            vector<PartOfExpression> stack_operators;
            for(unsigned long i = expression.vec.size()-1; i != -1; --i)
            {
                switch(expression.vec.at(i).type)
                {
                    case PartType::operatorPT:
                    {
                        answer << "Встретили (" << expression.vec.at(i).data.operatorP << ")\n";
                        if(stack_operators.empty())
                        {
                            answer << "Стек операторов пуст, поэтому кладём оператор в стек операторов\n";
                            stack_operators.push_back(expression.vec.at(i));
                            answer << "Стек операторов: ";
                            for(const auto& part_operators : stack_operators)
                            {
                                answer << part_operators.data.operatorP << " ";
                            }
                            answer << "\nСтек результата: ";
                            for(const auto& part_result : result)
                            {
                                switch(part_result.type)
                                {
                                    case PartType::operatorPT:
                                        answer << part_result.data.operatorP << " "; break;
                                    case PartType::operand:
                                        answer << part_result.data.operand << " ";   break;
                                    case PartType::variable:
                                    case PartType::bracket:
                                    case PartType::none:
                                        break;
                                }
                            }
                            answer << "\n\n";
                        }
                        else if(priority(expression.vec.at(i)) < priority(stack_operators.at(stack_operators.size()-1)))
                        {
                            answer << "Приоритетет \"" <<
                                   expression.vec.at(i).data.operatorP << "\" меньше чем у \"" <<
                                   stack_operators.at(stack_operators.size()-1).data.operatorP <<
                                   "\" поэтому выталкиваем в стек результата все операторы из стека результата,\n"
                                   "чей приоритет выше чем у \"" <<
                                   expression.vec.at(i).data.operatorP << "\"\n";

                            while(priority(stack_operators.at(stack_operators.size()-1)) > priority(expression.vec.at(i)))
                            {
                                result.push_back(stack_operators.at(stack_operators.size()-1));
                                stack_operators.erase(stack_operators.end()-1);
                                if(stack_operators.empty())
                                {
                                    break;
                                }
                            }
                            stack_operators.push_back(expression.vec.at(i));
                            answer << "Стек операторов: ";
                            for(const auto& part_operators : stack_operators)
                            {
                                answer << part_operators.data.operatorP << " ";
                            }
                            answer << "\nСтек результата: ";
                            for(const auto& part_result : result)
                            {
                                switch(part_result.type)
                                {
                                    case PartType::operatorPT:
                                        answer << part_result.data.operatorP << " "; break;
                                    case PartType::operand:
                                        answer << part_result.data.operand << " ";   break;
                                    case PartType::variable:
                                    case PartType::bracket:
                                    case PartType::none:
                                        break;
                                }
                            }
                            answer << "\n\n";
                        }
                        else
                        {
                            answer << "Приоритетет \"" <<
                                   expression.vec.at(i).data.operatorP << "\" больше или равен приоритету \"" <<
                                   stack_operators.at(stack_operators.size()-1).data.operatorP <<
                                   "\" поэтому кладём оператор в стек операторов\n";
                            stack_operators.push_back(expression.vec.at(i));
                            answer << "Стек операторов: ";
                            for(const auto& part_operators : stack_operators)
                            {
                                answer << part_operators.data.operatorP << " ";
                            }
                            answer << "\nСтек результата: ";
                            for(const auto& part_result : result)
                            {
                                switch(part_result.type)
                                {
                                    case PartType::operatorPT:
                                        answer << part_result.data.operatorP << " "; break;
                                    case PartType::operand:
                                        answer << part_result.data.operand << " ";   break;
                                    case PartType::variable:
                                    case PartType::bracket:
                                    case PartType::none:
                                        break;
                                }
                            }
                            answer << "\n\n";
                        }
                    }
                        break;
                    case PartType::operand:
                        answer << "Встретили (" << expression.vec.at(i).data.operand << ")\n";
                        answer << "Записываем в стек результата\n";
                        result.push_back(expression.vec.at(i));
                        answer << "Стек операторов: ";
                        for(const auto& part_operators : stack_operators)
                        {
                            answer << part_operators.data.operatorP << " ";
                        }
                        answer << "\nСтек результата: ";
                        for(const auto& part_result : result)
                        {
                            switch(part_result.type)
                            {
                                case PartType::operatorPT:
                                    answer << part_result.data.operatorP << " "; break;
                                case PartType::operand:
                                    answer << part_result.data.operand << " ";   break;
                                case PartType::variable:
                                case PartType::bracket:
                                case PartType::none:
                                    break;
                            }
                        }
                        answer << "\n\n";
                        break;
                    case PartType::bracket:
                    case PartType::none:
                    case PartType::variable:
                        break;
                }
            }
            answer << "Если стек операторов не пуст, выталкиваем всё,\n"
                      "что осталось, в стек результата, после чего переворачиваем его.\n\n";
            while(!stack_operators.empty())
            {
                result.push_back(stack_operators.at(stack_operators.size()-1));
                stack_operators.erase(stack_operators.end()-1);
            }
            answer << "Ответ: ";
            for(unsigned long i = result.size()-1; i != -1; --i)
            {
                switch(result.at(i).type)
                {
                    case PartType::operatorPT:
                        answer << result.at(i).data.operatorP << " "; break;
                    case PartType::operand:
                        answer << result.at(i).data.operand << " ";   break;
                    case PartType::variable:
                    case PartType::bracket:
                    case PartType::none:
                        break;
                }
            }
            return answer.str();

        }
        else // преобразование в обратную нотацию
        {
            answer << "Решение:\n"
                      "Читаем выражение слева направо.\n"
                      "Операнды (числа) выписываем в результат.\n"
                      "Операторы, в зависимости от их приоритета, либо кладём в стек операторов,\n"
                      "либо выписываем в результат.\n\n";
            vector<PartOfExpression> result;
            vector<PartOfExpression> stack_operators;
            for(const auto& part : expression.vec)
            {
                switch (part.type)
                {
                    case PartType::operatorPT:
                    {
                        answer << "Встретили (" << part.data.operatorP << ")\n";
                        if(!stack_operators.empty())
                        {
                            answer << "Если приоритет \"" << part.data.operatorP << "\" ,больше или равен приоритету \"" <<
                                   stack_operators.at(stack_operators.size()-1).data.operatorP << "\", "
                                                                                                  "выписываем в результат операторы из стека операторов, пока не встретим оператор, \n"
                                                                                                  "чей приоритет меньше приоритетета \"" << part.data.operatorP << "\"\n";
                            while (priority(part) <= priority(stack_operators.at(stack_operators.size()-1)))
                            {
                                result.push_back(stack_operators.at(stack_operators.size()-1));
                                stack_operators.erase(stack_operators.end()-1);
                                if(stack_operators.empty())
                                {
                                    break;
                                }
                            }
                        }
                        answer << "Помещаем в стек операторов\n";
                        stack_operators.push_back(part);
                        answer << "Cтек операторов: ";
                        for(const auto o : stack_operators)
                        {
                            answer << o.data.operatorP << " ";
                        }
                        answer << "\nРезультат: ";
                        for(const auto p : result)
                        {
                            switch (p.type)
                            {
                                case PartType::operatorPT:
                                    answer << p.data.operatorP << " ";
                                    break;
                                case PartType::operand:
                                    answer << p.data.operand << " ";
                                    break;
                                case PartType::variable:
                                case PartType::bracket:
                                case PartType::none:
                                    break;
                            }
                        }
                        answer << "\n\n";
                    }
                        break;
                    case PartType::operand:
                        answer << "Встретили (" << part.data.operand << ")\n";
                        answer << "Выписываем в результат\n";
                        result.push_back(part);
                        answer << "Cтек операторов: ";
                        for(const auto o : stack_operators)
                        {
                            answer << o.data.operatorP << " ";
                        }
                        answer << "\nРезультат: ";
                        for(const auto p : result)
                        {
                            switch (p.type)
                            {
                                case PartType::operatorPT:
                                    answer << p.data.operatorP << " ";
                                    break;
                                case PartType::operand:
                                    answer << p.data.operand << " ";
                                    break;
                                case PartType::variable:
                                case PartType::bracket:
                                case PartType::none:
                                    break;
                            }
                        }
                        answer << "\n\n";
                        break;
                    case PartType::variable:
                    case PartType::bracket:
                    case PartType::none:
                        break;
                }
            }
            answer << "Если в стеке остались операторы, выписываем их в результат.\n\n";
            while(!stack_operators.empty())
            {
                result.push_back(stack_operators.at(stack_operators.size()-1));
                stack_operators.erase(stack_operators.end()-1);
            }
            answer << "Ответ: ";
            for(const auto p : result)
            {
                switch (p.type)
                {
                    case PartType::operatorPT:
                        answer << p.data.operatorP << " ";
                        break;
                    case PartType::operand:
                        answer << p.data.operand << " ";
                        break;
                    case PartType::variable:
                    case PartType::bracket:
                    case PartType::none:
                        break;
                }
            }
            return answer.str();
        }
    }
}