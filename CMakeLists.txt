cmake_minimum_required(VERSION 3.16)
project(KP)

set(CMAKE_CXX_STANDARD 14)

include_directories(Generator)

add_executable(KP main.cpp generate_variant.cpp generate_variant.h generate_variants.cpp generate_variants.h gen_tasks_lists.cpp gen_tasks_lists.h gen_tasks_notations.cpp gen_tasks_notations.h gen_tasks_binary_tree.cpp gen_tasks_binary_tree.h rand.cpp rand.h expression.h expression.cpp generate_expression.cpp generate_expression.h generate_answer.cpp generate_answer.h binary_tree_functions.cpp binary_tree_functions.h student.cpp student.h functions_to_work_with_students.cpp functions_to_work_with_students.h exam.cpp exam.h)