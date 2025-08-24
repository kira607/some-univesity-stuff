#include "student.h"

bool check_string(const string &str)
{
    if(str.empty()) return true;
    for(auto s:str) //s каждый символ + по строке
        if(s >= 0) return true;
    return false;
}

Student::Student()
{
    name = "NONE";
    last_name = "NONE";
    dad_name = "NONE";

    group_number = 0;
    list_number = 0;

    score = 0;
    exam_mark = 0;
    UpdateMarkKR();

    data_init = time(nullptr);
    data_change = time(nullptr);
}

Student* Student::Edit()
{
    short option;
    cout<<"\n++++Редактор++++\n";
    while(true)
    {
        PrintNoTime();
        cout<<B;cout<<"|1|";cout<<N; cout<<"Имя\n";
        cout<<B;cout<<"|2|";cout<<N; cout<<"Фамилия\n";
        cout<<B;cout<<"|3|";cout<<N; cout<<"Отчетство\n";
        cout<<B;cout<<"|4|";cout<<N; cout<<"Номер группы\n";
        cout<<B;cout<<"|5|";cout<<N; cout<<"Оценка за экзамен\n";
        cout<<B;cout<<"|6|";cout<<N; cout<<"Баллы за к/р\n";
        cout<<R;cout<<"|0|"; cout<<"Вернуться в главное меню\n";
        cout<<N;

        input(option, "Выберите опцию: ");
        cout<<"\n";
        switch(option)
        {
            case 1:
            {
                do
                {
                    input(this->name, "Новое имя студента: ");
                }
                while(check_string(this->name));
                cout<<"Имя успешно изменено.\n";
                break;
            }
            case 2:
            {
                do
                {
                    input(this->last_name, "Новая фамилия студента: ");
                }
                while(check_string(this->last_name));
                cout<<"Фамилия успешно изменена.\n";
                break;
            }
            case 3:
            {
                do{ input(this->dad_name, "Новое отчество студента: ");}
                while(check_string(this->dad_name));
                cout<<"Отчество успешно изменено.\n";
                break;
            }
            case 4:
            {
                input(this->group_number, "Новый номер группы: ");
                cout<<"Номер группы изменён.\n";
                break;
            }
            case 5:
            {
                do
                {
                    input(this->exam_mark, "Оценка за экзамен: ");
                }while (this->exam_mark > 5 || this->exam_mark < 2);
                cout<<"Оценка за экзамен изменена.\n";
                break;
            }
            case 6:
            {
                do
                {
                    input(this->score, "Баллы за к/р: ");
                }while (this->score > 300 || this->score < -200);
                cout<<"Баллы за к/р изменены.\n";
                UpdateMarkKR();
                break;
            }
            case 0:
            {
                data_change = time(nullptr);
                return this;
            }
            default:
                cout<<R; cout<<"Значение не распознано!"<<endl; cout<<N;
        }
    }
}

string Student::GetTimeInit() const
{
    tm* tiinf = localtime(&this->data_init);
    return asctime(tiinf);
}

string Student::GetTimeChanged() const
{
    tm* tiinf = localtime(&this->data_change);
    return asctime(tiinf);
}

void Student::Print() const
{
    cout << "ФИО: " << last_name << " ";
    cout << name << " ";
    cout << dad_name << " ";
    cout << "(" << list_number << ")\n";
    cout << "гр. " << group_number << "\n";
    cout << "к/р " << score << " баллов (" << kr_mark << ")\t";
    cout << "Экзамен: " << exam_mark << "\n";
    cout << "Создан " << GetTimeInit();
    cout << "Изменён " << GetTimeChanged();
}

void Student::PrintNoTime() const
{
    cout << "ФИО: " << last_name << " ";
    cout << name << " ";
    cout << dad_name << " ";
    cout << "(" << list_number << ")\n";
    cout << "гр. " << group_number << "\n";
    cout << "к/р " << score << " баллов (" << kr_mark << ")\t";
    cout << "Экзамен: " << exam_mark << "\n";
}

void Student::UpdateMarkKR()
{
    if(score > 169)
    {
        kr_mark = 5;
    }
    else if(score > 139)
    {
        kr_mark = 4;
    }
    else if(score > 99)
    {
        kr_mark = 3;
    }
    else
    {
        kr_mark = 2;
    }
}

/*
int main()
{
    vector <Student> group_9;
    vector <Student> group_7;
    short option;
    setlocale(0,"");
    while (true)
    {
        cout<<B;cout<<">>Навигация по работе с данными о студентах:"<<endl; cout<<N;
        cout<<B;cout<<"|1|";cout<<N; cout<<"Создание новой записи"<<endl;
        cout<<B;cout<<"|2|";cout<<N; cout<<"Внесение изменений в имеющуюся запись"<<endl;
        cout<<B;cout<<"|3|";cout<<N; cout<<"Список данных по конкретной группе"<<endl;
        cout<<B;cout<<"|4|";cout<<N; cout<<"Список студентов с наивысшим среднем баллом по сессии"<<endl;
        cout<<B;cout<<"|5|";cout<<N; cout<<"Список количества студентов мужского и женского пола"<<endl;
        cout<<B;cout<<"|6|";cout<<N; cout<<"Список студентов, которые будут получать стипендию"<<endl;
        cout<<B;cout<<"|7|";cout<<N; cout<<"Список студентов с данными, которые не получат степендию при положительных оценках"<<endl;
        cout<<B;cout<<"|8|";cout<<N; cout<<"Список записей от пользователя в течение одного дня"<<endl;
        cout<<B;cout<<"|9|";cout<<N; cout<<"Список студентов с данными по конкретному номеру в списке"<<endl;
        cout<<B;cout<<"|10|";cout<<N; cout<<"Вывод всех данных"<<endl;
        cout<<B;cout<<"|11|";cout<<N; cout<<"Получить файл с выводом всех данных о студентах"<<endl;
        cout<<B;cout<<"|12|";cout<<N; cout<<"Составить очередь на заселение в общежитие"<<endl;
        cout<<R;cout<<"|0|"; cout<<"Завершить работу с данными"<<endl; cout<<N;
        input(option, "Выберите опцию: ");
        cout<<endl;

        switch(option)
        {
            case 1:
            {
                Student make;
                New_record(make);
                if (make.group_number == 9)
                {
                    make.list_number = group_9.size()+1;
                    group_9.push_back(make);

                    bool correct;
                    cout<<"Проверьте введённые данные. Они корректные? (Да - 1, Нет - 0): " << endl;
                    do{ input(correct, "Данные о студенте корректны? "); }
                    while(correct!=1&&correct!=0);

                    if (!correct)
                        Edit_record(group_9.at(group_9.size()-1));
                }
                else
                {
                    make.list_number = group_9.size()+1;
                    group_7.push_back(make);

                    bool correct;
                    cout<<"Проверьте введённые данные. Они корректные? (Да - 1, Нет - 0): " << endl;
                    do{ input(correct, "Данные о студенте корректны? "); }
                    while(correct!=1&&correct!=0);

                    if (!correct)
                        Edit_record(group_7.at(group_7.size()-1));
                }
                Print_one_record(make);



                break;
            }
            case 2:
            {
                cout<<"Студенты группы 9:"<<endl;
                for(int i=0;i<group_9.size();++i)
                {
                    cout<<i+1<<" "<<group_9.at(i).last_name<<" "<<group_9.at(i).name<<endl;
                }
                cout<<endl;
                cout<<"Студенты группы 7:"<<endl;
                for(int i=group_9.size();i<group_7.size()+group_9.size();++i)
                {
                    cout<<i+1<<" "<<group_7.at(i-group_9.size()).last_name<<" "<<group_7.at(i-group_9.size()).name<<endl;
                }
                short t;
                do{ input(t, "Выберите номер студента: ");}
                while(t>group_7.size()+group_9.size()||t<0);


                if(t<group_9.size())
                {
                    switch(Edit_record(group_9.at(t-1)))
                    {
                        case DEL_STUDENT:
                            group_9.erase(group_9.begin()+t); //метод возвр указатель на начало дин массива
                            break;
                        case MOVE_GR:
                            group_7.push_back(group_9.at(t));
                            group_9.erase(group_9.begin()+t); //метод возвр указатель на начало дин массива
                            break;
                        case NOTHING: break;
                    }
                }
                else
                {
                    switch(Edit_record(group_7.at(t-group_9.size()-1)))
                    {
                        case DEL_STUDENT:
                            group_7.erase(group_7.begin()+t-group_9.size()); //метод возвр указатель на начало дин массива
                            break;
                        case MOVE_GR:
                            group_9.push_back(group_7.at(t-group_9.size()));
                            group_7.erase(group_7.begin()+t-group_9.size()); //метод возвр указатель на начало дин массива
                            break;
                        case NOTHING: break;
                    }
                }


                break;

            }
            case 3:
            {
                short h;
                do{ input(h, "Cписок данных о студентах по какой группе? (7/9): "); }
                while(h!=7&&h!=9);
                if (h==7)
                {
                    cout << "Данные о студентах выбранной группы:" << endl;
                    Gr_records(group_7);
                }
                else
                {
                    cout << "Данные о студентах выбранной группы:" << endl;
                    Gr_records(group_9);
                }
                cout<<endl;
                break;
            }
            case 4:
            {
                // cout<<"Список студентов с наивысшим среднем баллом по сессии:"<<endl;
                HighMarks_records_L(group_7,group_9);
                cout<<endl;
                break;
            }
            case 5:
            {
                short M=0,F=0;
                for (auto s:group_7)
                {
                    if(s.sex=='1')
                        ++M;
                    else
                        ++F;
                }
                for (auto s:group_9)
                {
                    if(s.sex=='1')
                        ++M;
                    else
                        ++F;
                }
                cout<<"Количество студeнтов пола М - мужской: "<<M<<endl;
                cout<<"Количество студентов пола Ж - женский: "<<F<<endl;
                cout<<endl;
                break;
            }
            case 6:
            {
                short h=1; bool pdr=0;
                cout<<"Список студентов, которые будут получать стипендию: "<<endl;

                for(int i=0;i<group_7.size();++i)
                {
                    if(group_7.at(i).form_st!='F') break;
                    else if(group_7.at(i).marks_ex[0]<4||group_7.at(i).marks_ex[1]<4||group_7.at(i).marks_ex[2]<4) break;
                    else
                        for(int j=0;j<5;++j)
                        {
                            if(group_7.at(i).marks_test[j]<4)
                                break;
                            else if (j==4)
                            {
                                pdr=1;
                                cout << h << " " << group_7.at(i).last_name << " " << group_7.at(i).name << " " << group_7.at(i).dad_name << " группа:" << group_7.at(i).group_number << endl;
                                ++h;
                            }
                        }
                }

                for(int i=0;i<group_9.size();++i)
                {
                    if(group_9.at(i).form_st!='F') break;
                    else if(group_9.at(i).marks_ex[0]<4||group_9.at(i).marks_ex[1]<4||group_9.at(i).marks_ex[2]<4) break;
                    else
                        for(int j=0;j<5;++j)
                        {
                            if((group_9.at(i).marks_test[j]<4)) break;
                            else if (j==4)
                            {
                                pdr=1;
                                cout << h << " " << group_9.at(i).last_name << " " << group_9.at(i).name << " " << group_9.at(i).dad_name << " группа:" << group_9.at(i).group_number << endl;
                                ++h;
                            }
                        }
                }
                if(!pdr) cout<<"Таких студентов нет"<<endl;
                cout<<endl;
                break;
            }
            case 7:
            {
                short h=1; bool sik=0;
                cout<<"Список студентов, которые будут не получают стипендию при положительных оценках: "<<endl;
                for(int i=0;i<group_7.size();++i)
                {
                    if(group_7.at(i).form_st=='F') break;
                    else if(group_7.at(i).marks_ex[0]<4||group_7.at(i).marks_ex[1]<4||group_7.at(i).marks_ex[2]<4) break;
                    else
                        for(int j=0;j<5;++j)
                        {
                            if(group_7.at(i).marks_test[j]<4)
                                break;
                            else if (j==4)
                            {
                                sik=1;
                                cout<<h<<" ";
                                Print_one_record(group_7.at(i));
                                ++h;
                            }
                        }
                }
                for(int i=0;i<group_9.size();++i)
                {
                    if(group_9.at(i).form_st=='F') break;
                    else if(group_9.at(i).marks_ex[0]<4||group_9.at(i).marks_ex[1]<4||group_9.at(i).marks_ex[2]<4) break;
                    else
                        for(int j=0;j<5;++j)
                        {
                            if((group_9.at(i).marks_test[j]<4)) break;
                            else if (j==4)
                            {
                                sik=1;
                                cout<<h<<" ";
                                Print_one_record(group_9.at(i));
                                ++h;
                            }
                        }
                }
                if(!sik) cout<<"Таких студентов нет"<<endl;
                cout<<endl;
                break;
            }
            case 8:
            {
                vector<Student> am;
                vector<Student> pm;

                if(!group_7.empty())
                    for(int i = 0; i < group_7.size(); ++i)
                    {
                        if(check_time(group_7.at(i)) == "am")
                            am.push_back(group_7.at(i));
                        if(check_time(group_7.at(i)) == "pm")
                            pm.push_back(group_7.at(i));
                    }

                if(!group_9.empty())
                {
                    for(int i = 0; i < group_9.size(); ++i)
                    {
                        if(check_time(group_9.at(i)) == "am")
                            am.push_back(group_9.at(i));
                        if(check_time(group_9.at(i)) == "pm")
                            pm.push_back(group_9.at(i));
                    }
                }

                if(am.size()+pm.size() == 0)
                {
                    cout << "Сегодня нет редактирования" << endl;
                }

                if(am.size())
                {
                    cout << "AM---------" << endl;
                    for(auto s: am)
                        Print_one_record(s);
                }
                if(pm.size())
                {
                    cout << "PM---------" << endl;
                    for(auto s: pm)
                        Print_one_record(s);
                }
                cout<<endl;
                break;
            }
            case 9:
            {
                short y;
                do{ input(y, "Введите номер в списке, по которому ищете студента: ");}
                while(y<1);
                cout<<endl;
                if(y<=group_7.size())
                    Print_one_record(group_7.at(y-1));
                else
                    cout << "В группе 7 нет студентов с таким номером" << endl;

                if(y<=group_9.size())
                    Print_one_record(group_9.at(y-1));
                else
                    cout << "В группе 9 нет студентов с таким номером" << endl;
                cout<<endl;
                break;
            }
            case 10:
            {
                cout << "Группа 7: " << endl;
                Gr_records(group_7);
                cout << "Группа 9: " << endl;
                Gr_records(group_9);
                cout<<endl;
                break;
            }
            case 11:
            {
                ofstream fout("students.txt",ios::trunc|ios::out);
                if(!fout.is_open())
                {
                    cout << "Error: could not open file" << endl;
                    break;
                }

                for(int i = 0; i < group_7.size(); ++i)
                {
                    inFile(fout, group_7.at(i));
                }

                system("open -a TextEdit ./students.txt");
                break;
            }
            case 12:
            {
                if(group_7.size()+group_9.size() == 0)
                {
                    cout << "Ни в одной группе нет студентов" << endl;
                    break;
                }

                vector<Student> otherCity;
                vector<Student> thisCity;

                for(auto s : group_7)
                {
                    if(s.otherCity)
                        otherCity.push_back(s);
                    else
                        thisCity.push_back(s);
                }

                for(auto s : group_9)
                {
                    if(s.otherCity)
                        otherCity.push_back(s);
                    else
                        thisCity.push_back(s);
                }

                sortByMoney(otherCity);
                sortByMoney(thisCity);

                int i = 1;
                cout << "Очередь: " << endl;
                for(auto a:otherCity) {
                    cout << i << ':' << a.last_name <<
                         " " << a.name <<
                         " " << a.dad_name <<
                         " группа: " << a.group_number <<
                         " Доходы: " << a.money <<
                         " Иногородний: ";
                    if(a.otherCity) cout << "да"; else cout << "нет"; cout<<endl;
                    ++i;
                }
                for(auto a:thisCity) {
                    cout << i << ':' << a.last_name <<
                         " " << a.name <<
                         " " << a.dad_name <<
                         " группа: " << a.group_number <<
                         " Доходы: " << a.money <<
                         " Иногородний: ";
                    if(a.otherCity) cout << "да"; else cout << "нет"; cout<<endl;
                    ++i;
                }
                cout << endl;

                break;
            }
            case 0:
                cout<<"Выход завершён.."<<endl;
                return 0;
            default:
                cout<<R; cout<<"Значение не распознано!"<<endl; cout<<N;
        }
    }

}
*/