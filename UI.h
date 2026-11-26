#ifndef UI_H
#define UI_H

void print(struct Task* task, int x, int y, int z, char part);
void taskAdd(struct Task* head);
void eddit(struct Task* head, int c, int x);
void addCategoris(struct Task* head, int x);
void UIsort(struct Task* head);
int searchTask(int i, struct Task* head);


#endif