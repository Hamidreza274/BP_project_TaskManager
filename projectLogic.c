#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Data Structures
struct Date
{
    int year;
    int month;
    int day;
};

struct Str 
{
    char* string;
    struct Str* next;
    struct Str* prev;
};

struct Task
{
    char* name;
    char* description;
    int isComplate;
    int priority;
    int countCat;
    int countSub;
    struct Date deadline;
    struct Str* category;
    struct Task* parallelTask;
    struct Task* SubTask;
};


// create One Task
void setName(struct Task* task, char* name)
{
    task->name = calloc(100, sizeof(char));
    task->name = name;
}

void setDescription(struct Task* task, char* des)
{
    task->description = calloc(300, sizeof(char));
    task->description = des;
}

int isLeapYear(int year)
{
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        return 1;
    return 0;
}


int checkDate(int year, int month, int day)
{
    time_t currentTime;
    struct tm *localTime;
    time(&currentTime);
    localTime = localtime(&currentTime); 
    
    if (((localTime->tm_year + 1900 < year) ||
        (localTime->tm_year + 1900 == year && localTime->tm_mon + 1 < month) ||
        (localTime->tm_year + 1900 == year && localTime->tm_mon + 1 == month && localTime->tm_mday <= day)))
    {
        if ((month >= 1 && month <= 12) && 
            ((month == 2 && day >= 1 && day <= (isLeapYear(year) ? 29 : 28)) || 
            (month != 2 && ((month == 4 || month == 6 || month == 9 || month == 11) ? day <= 30 : day <= 31))))
            return 1; 
    }
    
    return 0;  
}


void setDate(struct Task* task, struct Date d)
{
        task->deadline = d;
}

struct Str* createCategory(char* string)
{
    struct Str* str = calloc(1, sizeof(struct Str));
    str->string = calloc(100, sizeof(char));
    str->string = string;
    str->next = NULL;
    str->prev = NULL;
    return str;
}

void setCategory(struct Task* task, char* string)
{
    struct Str* str = createCategory(string);
    task->countCat++;
    if (task->category == NULL)
    {
        task->category = str;
        return;
    }

    struct Str* current = task->category;

    while (current->next != NULL)
        current = current->next;

    current->next = str;
    str->prev = current;
}

void setPriority(struct Task* task, int priority)
{
    task->priority = priority;
}

void changeIsComplate(struct Task* task)
{
    task->isComplate = task->isComplate == 1 ? 0 : 1;
}

struct Task* createNewTask(char* name, char* des, struct Date d, int priority)
{
    struct Task* newTask = calloc(1, sizeof(struct Task));
    newTask->countCat = 0;
    newTask->SubTask = NULL;
    newTask->parallelTask = NULL;
    newTask->category = NULL;
    setName(newTask, name);
    setDescription(newTask, des);
    setDate(newTask, d);
    setPriority(newTask, priority);
    newTask->isComplate = 0;
    return newTask;
}


// connect Task
struct Task* taskLinkList(struct Task* head, char* name, char* des, struct Date d, int priority)
{
    struct Task* newTask = createNewTask(name, des, d, priority);
    head->countSub++;

    if (head->SubTask == NULL)
    {
        head->SubTask = newTask;
        return newTask;
    }

    struct Task* current = head->SubTask;

    while (current->parallelTask != NULL)
        current = current->parallelTask;

    current->parallelTask = newTask;
    return newTask;
}

struct Task* search(struct Task* head, int x)
{
    int i = 1;
    struct Task* current = head;

    while (x != i)
    {
        current = current->parallelTask;
        i++;
    }

    return current;
}

// Delete Task
void deleteTask(struct Task* head, struct Task* task)
{
    if (head->SubTask == task)
    {
        head->SubTask = task->parallelTask;
        free(task);
        return;
    }

    struct Task* current = head->SubTask;

    while (current->parallelTask != task)
        current = current->parallelTask;

    current->parallelTask = current->parallelTask->parallelTask;
    free(task);
}

// sort & swap
void eq(struct Task* t1, struct Task* t2)
{
    t1->name = t2->name;
    t1->description = t2->description;
    t1->countCat = t2->countCat;
    t1->countSub = t2->countSub;
    t1->priority = t2->priority;
    t1->isComplate = t2->isComplate;
    t1->deadline = t2->deadline;
    t1->SubTask = t2->SubTask;
    t1->category = t2->category;
}

void swap(struct Task* t1, struct Task* t2)
{
    struct Task* t3 = calloc(1, sizeof(struct Task));
    eq(t3, t1);
    eq(t1, t2);
    eq(t2, t3);
    free(t3);
}

void prioritySort(struct Task* head)
{
    struct Task* i = head;
    while (i->parallelTask != NULL)
    {
        struct Task* j = i->parallelTask;
        while (j != NULL)
        {
            if (i->priority > j->priority)
                swap(i, j);
            j = j->parallelTask;
        }
        i = i->parallelTask;
    }
}

void deadlineSort(struct Task* head)
{
    struct Task* i = head;
    while (i->parallelTask != NULL)
    {
        struct Task* j = i->parallelTask;
        while (j != NULL)
        {
            if ((i->deadline.year > j->deadline.year) ||
                ((i->deadline.year == j->deadline.year) && (i->deadline.month > j->deadline.month)) ||
                ((i->deadline.year == j->deadline.year) && (i->deadline.month == j->deadline.month) &&
                (i->deadline.day > j->deadline.day)))
                swap(i, j);
            j = j->parallelTask;
        }
        i = i->parallelTask;
    }
}


void alphabeticalSort(struct Task* head)
{
    struct Task* i = head;
    while (i->parallelTask != NULL)
    {
        struct Task* j = i->parallelTask;
        while (j != NULL)
        {
            if (strcasecmp(i->name, j->name) > 0)
                swap(i, j);

            j = j->parallelTask;
        }
        i = i->parallelTask;
    }
}


// int main ()
// {
//     struct Date d;
//     d.year = 2026;
//     d.month = 3;
//     d.day = 5;
//     struct Task* head = calloc(1, sizeof(struct Task));
//     head->SubTask = NULL;
//     taskLinkList(head, "hamed", "reza", d, 1);
//     taskLinkList(head, "reza", "reza", d, 3);
//     taskLinkList(head, "ali", "reza", d, 5);
//     struct Task* cur = head->SubTask;

//     while (cur != NULL)
//     {
//         printf("%s %s %d\n", cur->name, cur->description, cur->priority);
//         if (cur->SubTask != NULL)
//         {
//             struct Task* curr = cur->SubTask;
//             while (curr != NULL)
//             {
//                 printf("%s %s %d\n", curr->name, curr->description, curr->priority);
//                 curr = curr->parallelTask;
//             }
//         }
//         cur = cur->parallelTask;
//     }
// }