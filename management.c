#include <stdio.h>
#include "projectLogic.h"
#include "UI.h"
#include "json.h"
#include <stdlib.h>
#include <ncurses.h>

void management()
{

    struct Task* head = loadToC();
    struct Task* head_cpy = head;
    int c, i = 1, j = 1, k = 1, f = 0, num = 0;
    char part = 't';

    while (1)
    { 
        curs_set(0);
        print(head->SubTask, i, j, k, part);
        noecho();
        c = getch(); 
        echo();

        if (c == 'a')
        {
            if (part == 't')
                taskAdd(head);

            if (part == 'c')
                addCategoris(head->SubTask, i);

            if (part == 's')
                taskAdd(search(head->SubTask, i));
        }


        else if (c == 'q')
            break;

        else if (head->SubTask == NULL)
            continue;

        else if (c == 's')
            UIsort(head);

        else if (c == 'j')
        {
            if (part == 't' && i < head->countSub)
                i++;

            else if (part == 'c' && j < search(head->SubTask, i)->countCat)
                j++;

            else if (part == 's' && k < search(head->SubTask, i)->countSub)
                k++;
        }

        else if (c == 'k')
        {
            if (part == 't' && i > 1)
                i--;

            else if (part == 'c' && j > 1)
                j--;

            else if (part == 's' && k > 1)
                k--;
        }

        else if (c == 'l' && part == 't')
            part = 's';

        else if (c == 'h' && part == 's')
            part = 't';


        else if (c == 'd')
        {
            if (part == 't' && head->SubTask != NULL)
            {
                deleteTask(head, search(head->SubTask, i));
                head->countSub--;
                i = i != 1 ? i - 1: 1;
            }

            else if (part == 's')
            {
                struct Task* task = search(head->SubTask, i);

                if (task->SubTask != NULL)
                {
                    deleteTask(task, search(task->SubTask, k));
                    task->countSub--;
                    k = k != 1 ? k - 1: 1;
                }
            }
        }

        else if (c == 'e')
        {   
            if (part == 't')
                eddit(head->SubTask, 1, i);


            else if (part == 's')
                eddit(search(head->SubTask, i)->SubTask, 1, k);
        }

        else if (c == 'r')
        {   
            if (part == 't')
                eddit(head->SubTask, 2, i);

            else if (part == 's')
                eddit(search(head->SubTask, i)->SubTask, 2, k);
        }

        else if (c == 'n')
        {   
            if (part == 't')
                eddit(head->SubTask, 3, i);

            else if (part == 's')
                eddit(search(head->SubTask, i)->SubTask, 3, k);
        }

        else if (c == 'c')
        {
            if (f == 0)
            {
                part = 'c';
                f = 1;
            }

            else if (f == 1 && num == 1)
            {
                part = 't';
                j = 1;
                f = 0;
            }
            
            else 
            {
                num++;
                continue;
            }
        }

       else if (c == ' ')
        {   
            if (part == 't')
                eddit(head->SubTask, 4, i);

            else if (part == 's')
                eddit(search(head->SubTask, i)->SubTask, 4, k);
        }

        else if (c == 'w')
            saveTOFile(head->SubTask);

        else if (c == 'x')
            i = searchTask(i, head->SubTask);

        else if (c == '|' && part == 't')
        {
            struct Task* task = search(head->SubTask, i);
            head = task->SubTask != NULL ? task : head;
        }

        else if (c == 'z')
            head = head_cpy;

        num = 0;
    }

    endwin();
    free(head);
}

void cli()
{
    struct Task* task = loadToC()->SubTask;

    if (task != NULL)
    {
        for (int i = 1; task != NULL; i++, task = task->parallelTask)
        {
            if (task->isComplate)
                printf("%d. [X]", i);

            else
                printf("%d. [ ]", i);

            printf(" %s\n", task->name);
        }
    }
}