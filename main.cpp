#include <iostream>
#include <vector>

#include "generate_variants.h"
#include "student.h"
#include "functions_to_work_with_students.h"
#include "exam.h"

using namespace std;

int main()
{
    vector<Student> students;

    char option;
    while(true)
    {
        cout << "1 Добавить студента\n";
        cout << "2 Удалить студента\n";
        cout << "3 Редактировать данные о студенте\n";
        cout << "4 Вывести список (по оценкам за к/р)\n";
        cout << "5 Сгенерировать варианты к/р (+ответы)\n";
        cout << "6 Провести экзамен\n";
        cout << "7 Загрузить конфиг со списком\n";
        cout << ") Суецид\n";
        input(option,"Что делаем?: ");
        switch(option)
        {
            case '1': ///Добавить студента
            {
                students.emplace_back();
                (students.end()-1)->Edit();
                SortStudents(students);
                break;
            }
            case '2': ///Удалить студента
            {

                DeleteStudent(students);
                SortStudents(students);
                break;
            }
            case '3': ///Редактировать данные о студенте
            {
                if(students.empty())
                {
                    cout << "\nНекого редактировать. Список пустой\n\n";
                    break;
                }
                PrintByGroup(students);
                int edit = -1;
                while(edit > students.size() || edit < 0)
                {
                    cout<<"\n";
                    input(edit,"Номер студента (0 - отмена): ");
                }
                if(edit)
                {
                    students.at(edit-1).Edit();
                }
                SortStudents(students);
                break;
            }
            case '4': //Вывести список (по оценкам за к/р)
            {
                if(students.empty())
                {
                    cout << "\nНекого печатать. Список пустой\n\n";
                    break;
                }
                PrintByMarkKR(students);
                break;
            }
            case '5': //Сгенерировать варианты к/р (+ответы)
            {
                int number;
                cout<<"\n";
                input(number, "Сколько вариантов? (0 - отмена): ");
                if(number > 0)
                {
                    GenerateVariants(number);
                    cout<<"\n";
                }
                break;
            }
            case '6': //Провести экзамен
            {
                if(students.empty())
                {
                    cout << "\nНа экзамен никто не пришёл\n\n";
                    break;
                }
                Exam exam(students);
                exam.CreateQueue();
                if(exam.FillRoom(1))
                {
                    exam.Start(5);
                    exam.Finish(1);
                    exam.SetMarks(students);
                    exam.GenMarksList(students);
                    SortStudents(students);
                }
                else
                {
                    cout << "\nНикто не допущен на экзамен\n\n";
                }
                break;
            }
            case '7': //Загрузить конфиг со списком
            {
                LoadConfig(students);
                SortStudents(students);
                break;
            }
            case ')':
            {
                return 0;
            }
            default:
                cout << "Неверный ввод\n\n";
                break;
        }
    }
}


