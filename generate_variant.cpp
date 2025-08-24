#include <iostream>
#include "generate_variant.h"

void GenerateVariant(int number_of_variant)
{
    string name_of_variant_file = "../variants/variant_" + to_string(number_of_variant + 1);
    string name_of_answer_file = "../answers/answers_" + to_string(number_of_variant + 1);
    ofstream variant(name_of_variant_file);
    ofstream answers(name_of_answer_file);

    if(!variant.is_open())
    {
        return;
    }
    variant << "Вариант " << number_of_variant + 1 << "\n\n";
    variant << GenTasksLists(number_of_variant, answers);
    variant << GenTasksNotations(number_of_variant, answers);
    variant << GenTasksBinaryTree(number_of_variant, answers);
    //variant << GenTasksAlgorithmPK(number_of_variant);
}