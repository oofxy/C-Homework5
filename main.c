#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct date {
    int year;
    int month;
    int day;
};

struct student {
    int number;
    char name[10];
    double grade;
    struct date *birthday;
    struct student *next;
};

struct student *create_student(int number, char *name, double grade, int year, int month, int day) {
    struct student *new_student = (struct student*) malloc(sizeof(struct student));
    new_student->number = number;
    strcpy(new_student->name, name);
    new_student->grade = grade;
    new_student->birthday = (struct date*) malloc(sizeof(struct date));
    new_student->birthday->year = year;
    new_student->birthday->month = month;
    new_student->birthday->day = day;
    new_student->next = NULL;
    return new_student;
}

int main(){
    struct student *std1 = create_student(202611111, "Park", 3.42, 2005, 3, 15);
    struct student *std2 = create_student(202622222, "Kim", 4.31, 2004, 11, 2);
    struct student *std3 = create_student(202633333, "Lee", 2.98, 2006, 7, 21);
    struct student *std4 = create_student(0, "", 0.0, 0, 0, 0);

    std1->next = std2;
    std2->next = std3;
    std3->next = std4;

    int i = 1;
    char *best = (char*)malloc(sizeof(char) * 10);
    double total = 0;
    double average;
    struct student *head = std1;
    struct student *p;
    double placeholder = 0;

    scanf("%d %9s %lf", &std4->number, std4->name, &std4->grade);
    scanf("%d %d %d", &std4->birthday->year, &std4->birthday->month, &std4->birthday->day);
    
    for(p = head; p != NULL; p = p->next){
        printf("Student %d: %d %9s %.2f %04d-%02d-%02d\n", i, p->number,p->name,p->grade,p->birthday->year,p->birthday->month,p->birthday->day);
        i++;

        if(placeholder < p->grade){
            placeholder = p->grade;
            strcpy(best, p->name);
        }

        total += p->grade;
    }
    average = total / 4;

    printf("Total: %.2f\n", total);
    printf("Average: %.2f\n", average);
    printf("Best: %s\n", best);

    struct student *next;

    for (p = head; p != NULL; ) {
        next = p->next;

        free(p->birthday);
        free(p);

        p = next;
    }
    return 0;
}