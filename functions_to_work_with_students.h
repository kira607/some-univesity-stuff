#ifndef KP_FUNCTIONS_TO_WORK_WITH_STUDENTS_H
#define KP_FUNCTIONS_TO_WORK_WITH_STUDENTS_H

#include <iostream>

#include "student.h"

void SortStudents(vector<Student>& students);
void LoadConfig(vector<Student> &students);
void PrintByGroup(vector<Student>& students);
void PrintByMarkKR(vector<Student>& students);
int FindStudent(vector<Student>& students);
void DeleteStudent(vector<Student>& students);

#endif //KP_FUNCTIONS_TO_WORK_WITH_STUDENTS_H
