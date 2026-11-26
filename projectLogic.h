#ifndef PROJECTLOGIC_H
#define PROJECTLOGIC_H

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

void setName(struct Task* task, char* name);
void setDescription(struct Task* task, char* des);
int checkDate(int year, int month, int day);
void setDate(struct Task* task, struct Date d);
void setCategory(struct Task* task, char* string);
void setPriority(struct Task* task, int priority);
void changeIsComplate(struct Task* task);
struct Task* createNewTask(char* name, char* des, struct Date d, int priority);
struct Task* taskLinkList(struct Task* head, char* name, char* des, struct Date d, int priority);
struct Task* search(struct Task* head, int x);
void deleteTask(struct Task* head, struct Task* task);
void prioritySort(struct Task* head);
void deadlineSort(struct Task* head);
void alphabeticalSort(struct Task* head);

#endif