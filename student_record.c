#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50

struct Student {
    int id;
    char name[MAX_NAME];
    float grade;
};

void add_students(struct Student *s, int n);
void display_students(struct Student *s, int n);
void sort_students(struct Student *s, int n);
float calculate_average(struct Student *s, int n);
void find_top_student(struct Student *s, int n);
void performance_classification(struct Student *s, int n);

int main()
{
    int n = 10;
    int choice;

    printf("Student ID: 54321\n");
    printf("Analysis Function: Performance Classification\n\n");

    struct Student *students = (struct Student*)malloc(n * sizeof(struct Student));

    void (*menu_functions[5])(struct Student*, int) = {
        add_students,
        display_students,
        sort_students,
        find_top_student,
        performance_classification
    };

    do{
        printf("\nMENU\n");
        printf("1 Add Students\n");
        printf("2 Display Students\n");
        printf("3 Sort Students\n");
        printf("4 Find Top Student\n");
        printf("5 Custom Analysis\n");
        printf("6 Calculate Average\n");
        printf("7 Exit\n");
        printf("Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1: menu_functions[0](students,n); break;
            case 2: menu_functions[1](students,n); break;
            case 3: menu_functions[2](students,n); break;
            case 4: menu_functions[3](students,n); break;
            case 5: menu_functions[4](students,n); break;
            case 6: printf("Average Grade: %.2f\n",calculate_average(students,n)); break;
        }

    }while(choice!=7);

    free(students);
    return 0;
}

void add_students(struct Student *s, int n)
{
    for(int i=0;i<n;i++)
    {
        printf("\nStudent %d\n",i+1);
        printf("ID: ");
        scanf("%d",&(s+i)->id);

        printf("Name: ");
        scanf("%s",(s+i)->name);

        printf("Grade: ");
        scanf("%f",&(s+i)->grade);
    }
}

void display_students(struct Student *s, int n)
{
    printf("\nID\tName\tGrade\n");

    for(int i=0;i<n;i++)
    {
        printf("%d\t%s\t%.2f\n",
        (s+i)->id,
        (s+i)->name,
        (s+i)->grade);
    }
}

void sort_students(struct Student *s, int n)
{
    struct Student temp;

    for(int i=0;i<n-1;i++)
    {
        for(int j=i+1;j<n;j++)
        {
            if((s+i)->grade < (s+j)->grade)
            {
                temp = *(s+i);
                *(s+i) = *(s+j);
                *(s+j) = temp;
            }
        }
    }

    printf("Students sorted by grade.\n");
}

float calculate_average(struct Student *s, int n)
{
    float sum=0;

    for(int i=0;i<n;i++)
        sum += (s+i)->grade;

    return sum/n;
}

void find_top_student(struct Student *s, int n)
{
    float max = s->grade;
    int index = 0;

    for(int i=1;i<n;i++)
    {
        if((s+i)->grade > max)
        {
            max = (s+i)->grade;
            index = i;
        }
    }

    printf("\nTop Student\n");
    printf("ID: %d\n",(s+index)->id);
    printf("Name: %s\n",(s+index)->name);
    printf("Grade: %.2f\n",(s+index)->grade);
}

void performance_classification(struct Student *s, int n)
{
    printf("\nPerformance Classification\n");

    for(int i=0;i<n;i++)
    {
        printf("%s : ",(s+i)->name);

        if((s+i)->grade >= 80)
            printf("A\n");
        else if((s+i)->grade >= 70)
            printf("B\n");
        else if((s+i)->grade >= 60)
            printf("C\n");
        else
            printf("D\n");
    }
}
