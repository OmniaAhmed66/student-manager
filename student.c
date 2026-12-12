#include <stdio.h>
#include "student.h"

float read_grade(int number)
{
    float g;

    while (1) {
        printf("Grade %d: ", number);
        if (scanf("%f", &g) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            if (c == EOF)
                return 0;
            printf("Grade must be between 0 and 100.\n");
            continue;
        }
        if (g >= 0 && g <= 100)
            return g;
        printf("Grade must be between 0 and 100.\n");
    }
}

float compute_average(const Student *s)
{
    float sum = 0;
    int i;

    for (i = 0; i < NUM_GRADES; i++)
        sum += s->grades[i];
    return sum / NUM_GRADES;
}

void add_student(Student *list, int *count)
{
    int id, i;
    Student *s;

    if (*count == MAX_STUDENTS) {
        printf("List is full!\n");
        return;
    }

    printf("ID: ");
    scanf("%d", &id);
    if (find_student(list, *count, id) != NULL) {
        printf("ID already exists!\n");
        return;
    }

    s = list + *count;
    s->id = id;

    printf("Name: ");
    scanf(" %49[^\n]", s->name);

    for (i = 0; i < NUM_GRADES; i++)
        s->grades[i] = read_grade(i + 1);

    s->average = compute_average(s);
    (*count)++;
    printf("Student added.\n");
}

void print_student(const Student *s)
{
    int i;

    printf("%d %s", s->id, s->name);
    for (i = 0; i < NUM_GRADES; i++)
        printf(" %.1f", s->grades[i]);
    printf(" avg: %.2f\n", s->average);
}

void print_all(const Student *list, int count)
{
    const Student *p;

    if (count == 0) {
        printf("No students yet.\n");
        return;
    }
    for (p = list; p < list + count; p++)
        print_student(p);
}

Student *find_student(Student *list, int count, int id)
{
    Student *p;

    for (p = list; p < list + count; p++) {
        if (p->id == id)
            return p;
    }
    return NULL;
}

void swap_students(Student *a, Student *b)
{
    Student temp = *a;
    *a = *b;
    *b = temp;
}

void sort_by_average(Student *list, int count)
{
    int i, j;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (list[j].average < list[j + 1].average)
                swap_students(&list[j], &list[j + 1]);
        }
    }
}

void update_grades(Student *s)
{
    int i;

    for (i = 0; i < NUM_GRADES; i++)
        s->grades[i] = read_grade(i + 1);
    s->average = compute_average(s);
}

int delete_student(Student *list, int *count, int id)
{
    Student *p = find_student(list, *count, id);
    Student *end = list + *count;

    if (p == NULL)
        return 0;

    for (; p + 1 < end; p++)
        *p = *(p + 1);

    (*count)--;
    return 1;
}

void print_stats(const Student *list, int count)
{
    const Student *p;
    const Student *highest = list;
    const Student *lowest = list;
    float sum = 0;

    if (count == 0) {
        printf("No students yet.\n");
        return;
    }

    for (p = list; p < list + count; p++) {
        if (p->average > highest->average)
            highest = p;
        if (p->average < lowest->average)
            lowest = p;
        sum += p->average;
    }

    printf("Highest average: %.2f (%s)\n", highest->average, highest->name);
    printf("Lowest average: %.2f (%s)\n", lowest->average, lowest->name);
    printf("Class average: %.2f\n", sum / count);
}
