#include <stdio.h>
#include <jansson.h>
#include <stdlib.h>
#include <string.h>
#include "projectLogic.h"

json_t* structToJSON(struct Task* head, json_t* json)
{
    struct Task* task = head;

    while (task != NULL)
    {
        json_t* subJson = json_object();
        json_object_set_new(subJson, "name", json_string(task->name));
        json_object_set_new(subJson, "description", json_string(task->description));
        json_object_set_new(subJson, "countCat", json_integer(task->countCat));
        json_object_set_new(subJson, "countSub", json_integer(task->countSub));
        json_object_set_new(subJson, "isComplate", json_integer(task->isComplate));
        json_object_set_new(subJson, "priority", json_integer(task->priority));

        json_t* deadJson = json_object();
        json_object_set_new(deadJson, "year", json_integer(task->deadline.year));
        json_object_set_new(deadJson, "month", json_integer(task->deadline.month));
        json_object_set_new(deadJson, "day", json_integer(task->deadline.day));
        json_object_set_new(subJson, "deadline", deadJson);

        if (task->category != NULL)
        {
            struct Str* cat = task->category;
            json_t* catJson = json_array();

            while (cat != NULL)
            {
                json_array_append_new(catJson, json_string(cat->string));
                cat = cat->next;
            }

            json_object_set_new(subJson, "category", catJson);
        }

        json_t* arr = json_array();
        json_object_set_new(subJson, "SubTask", arr);

        if (task->SubTask != NULL)
        {
            structToJSON(task->SubTask, arr);
        }

        json_array_append_new(json, subJson);
        task = task->parallelTask;
    }

    return json;
}

void saveTOFile(struct Task* head)
{
    FILE* file = fopen("task.json", "w");
    json_t* arr = json_array();
    json_t* json = structToJSON(head, arr);
    json_dumpf(json, file, JSON_INDENT(4));
    json_decref(json);
    fclose(file);
}

void jsonToStruct(json_t* obj, struct Task* head)
{

    char* name = strdup(json_string_value(json_object_get(obj, "name")));
    char* description = strdup(json_string_value(json_object_get(obj, "description")));
    int priority = json_integer_value(json_object_get(obj, "priority"));
    int countCat = json_integer_value(json_object_get(obj, "countCat"));
    int countSub = json_integer_value(json_object_get(obj, "countSub"));
    int isComplate = json_integer_value(json_object_get(obj, "isComplate"));

    json_t* dead = json_object_get(obj, "deadline");
    int year = json_integer_value(json_object_get(dead, "year"));
    int month = json_integer_value(json_object_get(dead, "month"));
    int day = json_integer_value(json_object_get(dead, "day"));

    struct Date d =
    {
        .year = year,
        .month = month,
        .day = day
    };

    struct Task* newTask = taskLinkList(head, name, description, d, priority);
    newTask->isComplate = isComplate;


    json_t* cat = json_object_get(obj, "category");

    for (int j = 0; j < (int) json_array_size(cat); j++)
        setCategory(newTask, strdup(json_string_value(json_array_get(cat, j))));

    json_t* subtask = json_object_get(obj, "SubTask");

    for (int j = 0; j < (int) json_array_size(subtask); j++)
        jsonToStruct(json_array_get(subtask, j), newTask);

}

struct Task* loadToC()
{
    struct Task* head = calloc(1, sizeof(struct Task));
    head->SubTask = NULL;
    head->category = NULL;

    FILE* file = fopen("task.json", "r");
    json_t* json = json_loadf(file, 0, NULL);

    if (json != NULL)
    {
        for (int i = 0; i < (int) json_array_size(json); i++)
            jsonToStruct(json_array_get(json, i), head);
    }

    fclose(file);
    return head;
}

// int main()
// {
//     loadToC();
// }
