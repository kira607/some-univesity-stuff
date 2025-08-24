#ifndef KP_GENERATE_ANSWER_H
#define KP_GENERATE_ANSWER_H

#include <sstream>
#include <iomanip>

#include "expression.h"

string generateAnswer(const Expression& expression, int task_number, ExpressionType type_to_gen);

#endif //KP_GENERATE_ANSWER_H
