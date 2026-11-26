#include <stdio.h>
#include <ncurses.h>
#include <string.h>
#include "projectLogic.h"
#include <stdlib.h>

struct Task* printTask(struct Task* task, WINDOW* win, int x, char part, char p)
{
    struct Task* t = task;
    for (int i = 1; task != NULL; i++, task = task->parallelTask)
    {
        if (i == x)
        {
            t = task;
            if (part == p)
                wattron(win, COLOR_PAIR(2));
        }

        char a = task->isComplate == 1 ? 'X' : ' ';
        mvwprintw(win, i, 1, "%d.[%c] %s", task->priority, a, task->name);
        wattroff(win, COLOR_PAIR(2));
    }

    return t;
}

void print(struct Task* task, int x, int y, int z, char part)
{
    initscr();
    start_color();
    raw();
    init_pair(1, COLOR_YELLOW, COLOR_BLACK);
    init_pair(2, COLOR_BLACK, COLOR_YELLOW);

    WINDOW* win[5];
    win[0] = newwin(30, 88, 2, 2);
    win[1] = newwin(20, 88, 2, 92);
    win[2] = newwin(10, 88, 22, 92);
    win[3] = newwin(10, 88, 32, 2);
    win[4] = newwin(10, 88, 32, 92);

    for (int i = 0; i < 5; i++)
    {
        wbkgd(win[i], COLOR_PAIR(1));
        box(win[i], 0, 0);
    }

    mvwprintw(win[0], 0, 2, "Tasks");
    mvwprintw(win[1], 0, 2, "Description");
    mvwprintw(win[2], 0, 2, "Categories");
    mvwprintw(win[3], 0, 2, "Subtasks");
    mvwprintw(win[4], 0, 2, "Deadline");

    struct Task* t = printTask(task, win[0], x, part, 't');

    if (t != NULL)
        printTask(t->SubTask, win[3], z, part, 's');

    if (t != NULL)
    {
        struct Str* current = t->category;

        for (int i = 1; current != NULL; current = current->next, i++)
        {
            if (i == y && part == 'c')
                wattron(win[2], COLOR_PAIR(2));

            mvwprintw(win[2], i, 1, "%s", current->string);
            wattroff(win[2], COLOR_PAIR(2));
        }
    }

    if (t != NULL)
    {
        int year = t->deadline.year;
        int month = t->deadline.month;
        int day = t->deadline.day;

        mvwprintw(win[1], 1, 2, "%s", t->description);
        mvwprintw(win[4], 1, 2, "%04d/%02d/%02d", year, month, day);
    }

    for (int i = 0; i < 5; i++)
        wrefresh(win[i]);
}

void taskAdd(struct Task* head)
{
    char* name = calloc(10, sizeof(char));
    char* des = calloc(10, sizeof(char));
    char priority[10], year[5], day[3], month[3];
    struct Date d;
    
    WINDOW* input = newwin(30, 60, 5, 65);
    box(input, 0, 0);

    mvwprintw(input, 2, 1, "Please enter the name of the task: ");
    wgetstr(input, name);
    mvwprintw(input, 4, 1, "Please enter the task description: ");
    wgetstr(input, des);

    int i = 5;

    while (1)
    {
        mvwprintw(input, ++i, 1, "Please enter the task deadline ");
        mvwprintw(input, ++i, 1, "year: ");
        wgetstr(input, year);
        mvwprintw(input, ++i, 1, "month: ");
        wgetstr(input, month);
        mvwprintw(input, ++i, 1, "day: ");
        wgetstr(input, day);

        if (checkDate(atoi(year), atoi(month), atoi(day)))
            break;

        i++;
        mvwprintw(input, ++i, 1 ,"Please enter the correct amount!!");
    }

    while (1)
    {
        char * end;
        mvwprintw(input, ++i, 1, "Please enter the task prioritye: ");
        wgetstr(input, priority);
        int x = strtol(priority, &end, 10);

        if (*end == '\0' && x < 10 && x > 0)
            break;

        mvwprintw(input, ++i, 1, "Please enter the correct amount!!");
    }

    d.year = atoi(year);
    d.month = atoi(month);
    d.day = atoi(day);
    
    taskLinkList(head, name, des, d, atoi(priority));
    prioritySort(head->SubTask);
    clear(); 
    refresh();
}

void eddit(struct Task* head, int c, int x)
{

    struct Task* task = search(head, x);

    if (c == 4)
    {
        changeIsComplate(task);
        return;
    }

    WINDOW* win = newwin(15, 50, 10, 65);
    box(win, 0, 0);
    char* str = calloc(100, sizeof(char));

    if (c == 1)
    {
        mvwprintw(win, 2, 1, "Name Task change");
        mvwprintw(win, 4, 1, "Enter the new Name: ");
        wgetstr(win, str);
        setName(task, str);
    }

    else if (c == 2)
    {
        mvwprintw(win, 2, 1, "Description change");
        mvwprintw(win, 4, 1, "Enter the new Description: ");
        wgetstr(win, str);
        setDescription(task, str);
    }

    else if (c == 3)
    {
        char* month = calloc(10, sizeof(char));
        char* day = calloc(10, sizeof(char));
        struct Date d;
        mvwprintw(win, 2, 1, "Deadline change");
        mvwprintw(win, 4, 1, "Enter the year: ");
        wgetstr(win, str);
        mvwprintw(win, 5, 1, "Enter the month: ");
        wgetstr(win, month);
        mvwprintw(win, 6, 1, "Enter the day: ");
        wgetstr(win, day);
        wrefresh(win);
        
        d.year = atoi(str);
        d.month = atoi(month);
        d.day = atoi(day);

        setDate(task, d);
    }

    clear(); 
    refresh();

}

void addCategoris(struct Task* head, int x)
{
    struct Task* task = search(head, x);
    WINDOW* win = newwin(15, 50, 10, 65);
    box(win, 0, 0);
    char* string = calloc(100, sizeof(char));

    mvwprintw(win, 2, 1, "Please enter the categories ");
    wgetstr(win, string);
    wrefresh(win);
    setCategory(task, string);
    clear(); 
    refresh();
}

void UIsort(struct Task* head)
{
    int i = 1, ch;
    WINDOW* win = newwin(15, 50, 10, 65);
    box(win, 0, 0);
    wbkgd(win, COLOR_PAIR(1));
    mvwprintw(win, 2, 1, "Choose your head type");

    while (1)
    {

        wattron(win, COLOR_PAIR(i == 1 ? 2: 1));
        mvwprintw(win, 5, 1, "Sort by priority");
        wattroff(win, COLOR_PAIR(i == 1 ? 2: 1));

        wattron(win, COLOR_PAIR(i == 2 ? 2: 1));
        mvwprintw(win, 6, 1, "Sort by deadline");
        wattroff(win, COLOR_PAIR(i == 2 ? 2: 1));

        wattron(win, COLOR_PAIR(i == 3 ? 2: 1));
        mvwprintw(win, 7, 1, "Sort by alphabet");
        wattroff(win, COLOR_PAIR(i == 3 ? 2: 1));

        wrefresh(win);

        ch = getch();
        if (ch == 'j')
            i = i < 3 ? i + 1: 3;

        else if (ch == 'k')
            i = i > 1 ? i - 1: 1;

        else if (ch == '\n')
            break; 

    }

    if (i == 1) prioritySort(head->SubTask);
    else if (i == 2) deadlineSort(head->SubTask);
    else alphabeticalSort(head->SubTask);

    clear();
    refresh(); 
}

int searchTask(int i, struct Task* head)
{
    int j = 1;
    char* string = calloc(100, sizeof(char));
    WINDOW* win = newwin(15, 50, 10, 65);
    box(win, 0, 0);
    wbkgd(win, COLOR_PAIR(1));
    mvwprintw(win, 2, 1, "Search by Name");
    mvwprintw(win, 5, 1, "please enter the name: ");
    wgetstr(win, string);
    wrefresh(win);

    while (head != NULL)
    {
        if (!strcmp(head->name, string))
        {
            clear();
            refresh();
            free(string);
            return j;
        }

        j++;
        head = head->parallelTask;
    }

    mvwprintw(win, 6, 1, "NOT FOUND!");
    mvwprintw(win, 7, 1, "press any key");
    wrefresh(win);
    getch();
    clear();
    refresh();
    free(string);
    return i;
}

// int main()
// {
//     struct Date d;
//     d.year = 2026;
//     d.month = 3;
//     d.day = 5;
//     struct Task* head = calloc(1, sizeof(struct Task));
//     head->SubTask = NULL;
//     head->countSub = 0;
//     // taskAdd(head);
//     taskLinkList(head, "hamed", "reza", d, 1);
//     taskLinkList(head, "reza", "reza", d, 3);
//     taskLinkList(head, "ali", "reza", d, 5);
//     setCategory(head->SubTask, "amo");
//     setCategory(head->SubTask, "ala");
//     printf("%d", head->countSub);
//     // print(head->SubTask, 1, 't');
//     // printf("%d", head->SubTask->deadline.year);
// }