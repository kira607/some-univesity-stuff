#ifndef KP_STUDENT_H
#define KP_STUDENT_H

#define R "\e[31m";
#define N "\e[0m";
#define B "\e[36m";

#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <algorithm>
#include <fstream>

using namespace std;

struct Student
{
    Student();
    Student* Edit();

    void Print() const;
    void PrintNoTime() const;

    string GetTimeInit() const;
    string GetTimeChanged() const;
    void UpdateMarkKR();

    string name{};
    string last_name{};
    string dad_name{};

    short group_number{};
    short list_number{};

    int score{};
    int kr_mark{};
    int exam_mark{};

    time_t data_init{};
    time_t data_change{};


};

bool check_string(const string &str);

template <typename T>
void input(T &data, const string& out)
{
    while (true)
    {
        cout << out;
        cin >> data;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

    }
}

#endif //KP_STUDENT_H
