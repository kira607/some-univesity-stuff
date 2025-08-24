#include "functions_to_work_with_students.h"

void SortStudents(vector<Student>& students)
{
    sort(students.begin(),students.end(),[](const Student& s1, const Student& s2)
    {
        return s1.group_number < s2.group_number;
    });
    auto it_start = students.begin();
    auto it_end = students.begin();
    while(it_end < students.end())
    {
        while (it_start->group_number == it_end->group_number)
        {
            if (it_end != students.end())
            {
                ++it_end;
            }
            else
            {
                break;
            }
        }
        sort(it_start,it_end,[](const Student& s1, const Student& s2)
        {
            return s1.last_name < s2.last_name;
        });
        short i = 1;
        for(auto it = it_start; it < it_end; ++it)
        {
            it->list_number = i;
            ++i;
        }
        it_start = it_end;
    }
}

void LoadConfig(vector<Student> &students)
{
    ifstream fin("../list.stud");
    while(!fin.eof())
    {
        Student student;
        fin >> student.last_name;
        fin >> student.name;
        fin >> student.dad_name;
        fin >> student.group_number;
        fin >> student.score;
        fin >> student.exam_mark;
        student.UpdateMarkKR();
        students.push_back(move(student));
    }
}

void PrintByGroup(vector<Student>& students)
{
    SortStudents(students);
    int i = 1;
    for(const auto& s : students)
    {
        cout << i << " ";
        s.Print();
        cout << "\n";
        ++i;
    }
}

void PrintByMarkKR(vector<Student>& students)
{
    sort(students.begin(),students.end(),[](const Student& s1, const Student& s2)
    {
        return s1.score > s2.score;
    });

    int i = 1;
    for(const auto& s : students)
    {
        cout << i << " ";
        s.Print();
        cout << "\n";
        ++i;
    }
}

int FindStudent(vector<Student>& students)
{
    if(students.empty())
    {
        cout << "Нет студентов в списке\n\n";
        return -1;
    }
    string last_name_to_find;
    input(last_name_to_find,"Фамилия: ");
    sort(students.begin(),students.end(),[](const Student& s1, const Student& s2)
    {
        return s1.last_name < s2.last_name;
    });
    int i = 0;
    for(auto s = students.begin(); s < students.end(); ++s)
    {
        if(s->last_name == last_name_to_find)
        {
            if(s == students.end()-1)
            {
                return i;
            }
            if((s+1)->last_name == last_name_to_find)
            {
                int j = 1;
                auto s1 = s;
                while(s1->last_name == last_name_to_find)
                {
                    cout << j << " ";
                    s1->PrintNoTime();
                    cout << "\n";
                    ++j;
                    ++s1;
                }
                int number = -1;
                while(number < 0 || number > j)
                {
                    input(number, "Номер студента:");
                }
                return number;
            }
            else
            {
                return i;
            }
        }
        else if(s == students.end()-1)
        {
            return -1;
        }
        ++i;
    }
}

void DeleteStudent(vector<Student>& students)
{
    if(students.empty())
    {
        cout << "Нет студентов в списке\n\n";
        return;
    }
    string last_name_to_kill;
    cout<<"\n";
    input(last_name_to_kill,"Фамилия удаляемого (0 - отмена): ");
    if(last_name_to_kill == "0")
    {
        cout<<"\n";
        return;
    }
    sort(students.begin(),students.end(),[](const Student& s1, const Student& s2)
    {
        return s1.last_name < s2.last_name;
    });
    for(auto s = students.begin(); s < students.end(); ++s)
    {
        if(s->last_name == last_name_to_kill)
        {
            if(s == students.end()-1)
            {
                students.erase(s);
                cout<<"\nСтудент удален.\n";
                return;
            }
            if((s+1)->last_name == last_name_to_kill)
            {
                int i = 1;
                auto s1 = s;
                while(s1->last_name == last_name_to_kill)
                {
                    cout << i << " ";
                    s1->PrintNoTime();
                    cout << "\n";
                    ++i;
                    ++s1;
                }
                int number = -1;
                while(number < 0 || number > i)
                {
                    cout<<"\n";
                    input(number, "Номер удаляемого студента:");
                }
                cout<<"\nСтудент удален.\n";
                students.erase(s+number-1);
                return;
            }
            else
            {
                students.erase(s);
                cout<<"\nСтудент удален.\n";
                return;
            }
        }
        else if(s == students.end()-1)
        {
            cout << "\nНет такого студента\n\n";
            return;
        }
    }
}
