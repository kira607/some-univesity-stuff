#include <iostream>
#include "gen_tasks_lists.h"

string GenTasksLists(int number_of_variant, ofstream &answers)
{
    stringstream result;

    /// 1 //////////////////////////////////////////////////////////////////////////////////////////////

    const string singly_linked = "о/с";
    const string doubly_linked = "д/с";

    struct Question
    {
        string begin;
        string list_type;
        string end;
        string variants;
    };

    array<Question,6> questions_1;

    questions_1[0].begin = "С помощью какой структуры данных реализуется ";
    questions_1[0].end   = " список?\n\n";
    questions_1[0].variants = "a)struct\n"
                            "b)int\n"
                            "c)class\n"
                            "d)queue\n\n";

    questions_1[1].begin = "Какое минимальное количество полей необходимо для реализации ";
    questions_1[1].end   = " списка?\n\n";
    questions_1[1].variants = "a)1\n"
                            "b)2\n"
                            "c)3\n"
                            "d)4\n"
                            "e)5\n"
                            "f)0\n\n";

    questions_1[2].begin = "На какой элемент указывает указатель next последнего узла ";
    questions_1[2].end   = " списка?\n\n";
    questions_1[2].variants = "a)первый\n"
                            "b)на себя\n"
                            "c)никакой\n"
                            "d)у данного списка нет такого поля\n\n";

    questions_1[3].begin = "На какой элемент указывает указатель prev первого узла ";
    questions_1[3].end   = " списка?\n\n";
    questions_1[3].variants = "a)первый\n"
                            "b)на себя\n"
                            "c)никакой\n"
                            "d)у данного списка нет такого поля\n\n";

    questions_1[4].begin = "В ";
    questions_1[4].end   = " списке из 10 элементов как получить доступ к 5му элементу?\n\n";
    questions_1[4].variants = "a)вызвать оператор [5]\n"
                              "b)перейти по указателю next от корня 5 раз\n"
                              "c)скопировать все элементы списка в массив и обратиться к массиву\n"
                              "d)никак\n\n";

    questions_1[5].begin = "Можно ли удалить корень ";
    questions_1[5].end   = " списка?\n\n";
    questions_1[5].variants = "a)да\n"
                            "b)нет\n"
                            "c)да, если корень - единственный элемент\n"
                            "d)зависит от архитектуры процессора\n\n";

    int i = Rand(0,5);
    switch (Rand(0,1))
    {
        case 0:
            questions_1.at(i).list_type = singly_linked;
            break;
        case 1:
            questions_1.at(i).list_type = doubly_linked;
            break;
    }

    result << "Задание 1\n";
    result << questions_1.at(i).begin << questions_1.at(i).list_type <<
              questions_1.at(i).end << questions_1.at(i).variants;

    answers << "1) ";
    switch (i)
    {
        case 0:
            answers << 'a';
            break;
        case 1:
            if(questions_1.at(i).list_type == singly_linked)
            {
                answers << 'b';
            }
            else
            {
                answers << 'c';
            }
            break;
        case 2:
            answers << 'c';
            break;
        case 3:
            if(questions_1.at(i).list_type == singly_linked)
            {
                answers << 'd';
            }
            else
            {
                answers << 'c';
            }
            break;
        case 4:
            answers << 'b';
            break;
        case 5:
            answers << 'a';
            break;
    }
    answers << "\n";
    /// 2 3 //////////////////////////////////////////////////////////////////////////////////////////////
    array<string,11> questions_2_3;
    questions_2_3[0] = "Как вставить новый корневой узел в ДЛС?\n\n"
                       "a)изменить prev указатель прошлого корневого узла \n"
                       "b)изменить prev указатель прошлого корневого узла, а также указатель на корень и связать новый узел со списком\n"
                       "c)просто вставить\n\n";
    questions_2_3[1] = "Какая проблема может возникнуть с взаимообменом элементов ДЛС?\n\n"
                       "a)никакая\n"
                       "b)такой операции в ДЛС нет \n"
                       "c)возможна путаница в указателях\n\n";
    questions_2_3[2] = "Как вставить узел в конец ДЛС?\n\n"
                       "a)изменить tail и связать новый узел со списком\n"
                       "b)вставка возможна только в начало\n"
                       "c)связать новый узел со старым\n\n";
    questions_2_3[3] = "Как удалить первый узел в ДЛС?\n\n"
                       "a)изменить адрес первого узла на адрес элемента за ним\n"
                       "b)освободить динамическую память от первого узла\n"
                       "c)изменить адрес первого элемента на адрес последнего элемента\n"
                       "d)изменить адрес первого узла на адрес элемента за ним и освободить память от первого узла\n\n";
    questions_2_3[4] = "Какие операции при работе со списками возможны?\n\n"
                       "a)создание списка и его удаление\n"
                       "b)вставка нового узла и удаление узлов\n"
                       "c)доступ к заданному узлу\n"
                       "d)перестановка узла списка на новую позицию внутри списка\n"
                       "e)все вышеперечисленные\n\n";
    questions_2_3[5] = "Что необходимо знать для полноценной работы со списками?\n\n"
                       "a)количество его узлов\n"
                       "b)адрес последнего узла\n"
                       "c)информационную часть всех узлов\n"
                       "d)адрес первого элемента\n\n";
    questions_2_3[6] = "Как удалить последний узел в ДЛС?\n\n"
                       "a)осовободить динамическую память\n"
                       "b)изменить значение указателя предпослнего элемента и освободить память от последнего\n"
                       "c)нет верного ответа\n\n";
    questions_2_3[7] = "Как удалить узел из середины ДЛС?\n\n"
                       "a)изменить указатели prev и next предыдущего и следующего элемента, связав их вместе\n"
                       "b)узменить указатели prev у предыдущего узла и next у следующего узла\n"
                       "c)среди вариантов нет верного\n\n";
    questions_2_3[8] = "Какие манипуляции со вставкой возможны в списке?\n\n"
                       "a)Вставка в конец списка\n"
                       "b)Вставка в начало списка\n"
                       "c)Вставка в середину\n"
                       "d)Вставка в конец и начало\n"
                       "e)Все вышеперечисленные\n\n";
    questions_2_3[9] = "Можно ли реализовать удаление и получение узла по индексу и по значению?\n\n"
                       "a)Да\n"
                       "b)Нет\n"
                       "c)В некоторых случаях\n\n";
    questions_2_3[10] = "В чем главное достоинство работы со списками?\n\n"
                        "a)Их скорость вставки, удаления и поиска узла, обмена относительно массивов\n"
                        "b)Манипуляции осуществляются с адресными частями без перезаписи всего списка\n"
                        "c)Оба варианта верны\n\n";

    int j2, j1 = Rand(0,10);
    result << "Задание 2\n";
    result << questions_2_3.at(j1);
    do
    {
        j2 = Rand(0,10);
    }while(j1==j2);
    result << "Задание 3\n";
    result << questions_2_3.at(j2);

    answers << "2) ";
    switch (j1)
    {
        case 0:  answers << 'b'; break;
        case 1:  answers << 'c'; break;
        case 2:  answers << 'a'; break;
        case 3:  answers << 'd'; break;
        case 4:  answers << 'e'; break;
        case 5:  answers << 'd'; break;
        case 6:  answers << 'b'; break;
        case 7:  answers << 'c'; break;
        case 8:  answers << 'e'; break;
        case 9:  answers << 'a'; break;
        case 10: answers << 'b'; break;
        default: break;
    }
    answers << "\n";

    answers << "3) ";
    switch (j2)
    {
        case 0:  answers << 'b'; break;
        case 1:  answers << 'c'; break;
        case 2:  answers << 'a'; break;
        case 3:  answers << 'd'; break;
        case 4:  answers << 'e'; break;
        case 5:  answers << 'd'; break;
        case 6:  answers << 'b'; break;
        case 7:  answers << 'c'; break;
        case 8:  answers << 'e'; break;
        case 9:  answers << 'a'; break;
        case 10: answers << 'b'; break;
        default: break;
    }
    answers << "\n\n";

    return result.str();
}

///+ _ + - > + _ +
///| 5 |     | 6 |
///+ - + < - + - +