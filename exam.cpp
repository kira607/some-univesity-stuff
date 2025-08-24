#include "exam.h"

Exam::Exam(vector<Student> &students)
{
    queue = students;
}

void Exam::CreateQueue()
{
    sort(queue.begin(),queue.end(),[](const Student& s1, const Student& s2)
    {
        return s1.score > s2.score;
    });
    auto it_start = queue.begin();
    auto it_end = queue.begin();
    while(it_end < queue.end())
    {
        while (it_start->score == it_end->score)
        {
            if (it_end != queue.end())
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

bool Exam::FillRoom(int time_to_get_in)
{
    while(!queue.empty())
    {
        this_thread::sleep_for(chrono::seconds(time_to_get_in));
        if((queue.end()-1)->kr_mark == 2)
        {
            break;
        }
        exam.push_back(*(queue.end()-1));
        queue.erase(queue.end() - 1);
    }
    return !queue.empty();
}

void Exam::Start(int exam_time)
{
    this_thread::sleep_for(chrono::seconds(exam_time));
}

void Exam::Finish(int time_to_get_out)
{
    while(!exam.empty())
    {
        this_thread::sleep_for(chrono::seconds(1));
        finished.push_back(*(exam.end()-1));
        exam.erase(exam.end() - 1);
    }
}

void Exam::SetMarks(vector<Student> &students)
{
    for(auto& s : students)
    {
        if(s.kr_mark == 2)
        {
            continue;
        }
        cout << s.last_name << " ";
        cout << s.name << " ";
        cout << s.dad_name << " ";
        cout << s.group_number << " ";
        do
        {
            input(s.exam_mark," Оценка: ");
        }while (s.exam_mark < 2 || s.exam_mark > 5);

        cout << "\n";
    }

}

void Exam::GenMarksList(vector<Student> &students)
{
    ofstream file("exam_marks_list.txt");
    for(const auto& s : students)
    {
        file << s.last_name << " ";
        file << s.name << " ";
        file << s.dad_name << " ";
        file << s.group_number << " Оценка: ";
        switch (s.exam_mark)
        {
            case 5: file << "отл"; break;
            case 4: file << "хор"; break;
            case 3: file << "удов"; break;
            case 2: file << "неудов"; break;
            default: file << "н/з"; break;
        }
        file << "\n";
    }
}