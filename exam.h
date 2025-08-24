#ifndef KP_EXAM_H
#define KP_EXAM_H

#include <thread>
#include <chrono>

#include "student.h"

using namespace std;

struct Exam
{
    explicit Exam(vector<Student> &students);
    void CreateQueue();
    bool FillRoom(int time_to_get_in);
    void Start(int exam_time);
    void Finish(int time_to_get_out);
    void SetMarks(vector<Student> &students);
    void GenMarksList(vector<Student> &students);

    vector<Student> queue;
    vector<Student> exam;
    vector<Student> finished;
};

#endif //KP_EXAM_H
