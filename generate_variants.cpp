#include "generate_variants.h"

void GenerateVariants(int number_of_variants)
{
    for(int i = 0; i < number_of_variants; ++i)
    {
        GenerateVariant(i);
    }
}