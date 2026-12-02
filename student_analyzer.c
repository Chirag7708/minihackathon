#include <stdio.h>

#define MAX 100
#define SUBJECTS 5
#define PASS_MARK 40

struct Student
{
    char name[50];
    int rollNo;
    int marks[SUBJECTS];
    int total;
    float percentage;
    char grade[3];
    int pass;
};

void enterStudents(struct Student students[], int *n);
void calculateResult(struct Student *s);
void displayResults(struct Student students[], int n);
void displayClassPerformance(struct Student students[], int n);
void assignGrade(struct Student *s);

int main()
{
    struct Student students[MAX];

    int n = 0;
    int choice;

    do
    {
        printf("\n========================================\n");
        printf("       STUDENT RESULT ANALYZER\n");
        printf("========================================\n");

        printf("1. Enter Student Details and Marks\n");
        printf("2. Display Student Results\n");
        printf("3. Display Class Performance\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                enterStudents(students, &n);
                break;

            case 2:
                if(n == 0)
                {
                    printf("\nNo student data available!\n");
                    printf("Please enter student details first.\n");
                }
                else
                {
                    displayResults(students, n);
                }
                break;

            case 3:
                if(n == 0)
                {
                    printf("\nNo student data available!\n");
                    printf("Please enter student details first.\n");
                }
                else
                {
                    displayClassPerformance(students, n);
                }
                break;

            case 4:
                printf("\nProgram terminated successfully.\n");
                break;

            default:
                printf("\nInvalid choice! Please enter 1 to 4.\n");
        }

    } while(choice != 4);

    return 0;
}

void enterStudents(struct Student students[], int *n)
{
    int i, j;

    do
    {
        printf("\nEnter number of students (1-%d): ", MAX);
        scanf("%d", n);

        if(*n <= 0 || *n > MAX)
        {
            printf("Invalid number of students!\n");
        }

    } while(*n <= 0 || *n > MAX);

    for(i = 0; i < *n; i++)
    {
        printf("\n----------------------------------------\n");
        printf("Enter details for Student %d\n", i + 1);
        printf("----------------------------------------\n");

        printf("Enter name: ");
        scanf(" %49[^\n]", students[i].name);

        printf("Enter roll number: ");
        scanf("%d", &students[i].rollNo);

        for(j = 0; j < SUBJECTS; j++)
        {
            do
            {
                printf("Enter marks for Subject %d (0-100): ", j + 1);
                scanf("%d", &students[i].marks[j]);

                if(students[i].marks[j] < 0 ||
                   students[i].marks[j] > 100)
                {
                    printf("Invalid marks! Enter marks between 0 and 100.\n");
                }

            } while(students[i].marks[j] < 0 ||
                    students[i].marks[j] > 100);
        }

        calculateResult(&students[i]);
    }

    printf("\nStudent data entered successfully!\n");
}

void calculateResult(struct Student *s)
{
    int i;

    s->total = 0;
    s->pass = 1;

    for(i = 0; i < SUBJECTS; i++)
    {
        s->total = s->total + s->marks[i];

        if(s->marks[i] < PASS_MARK)
        {
            s->pass = 0;
        }
    }

    s->percentage = s->total / 5.0;

    assignGrade(s);
}

void assignGrade(struct Student *s)
{
    if(s->pass == 0)
    {
        s->grade[0] = 'F';
        s->grade[1] = '\0';
    }
    else if(s->percentage >= 90)
    {
        s->grade[0] = 'A';
        s->grade[1] = '+';
        s->grade[2] = '\0';
    }
    else if(s->percentage >= 80)
    {
        s->grade[0] = 'A';
        s->grade[1] = '\0';
    }
    else if(s->percentage >= 70)
    {
        s->grade[0] = 'B';
        s->grade[1] = '\0';
    }
    else if(s->percentage >= 60)
    {
        s->grade[0] = 'C';
        s->grade[1] = '\0';
    }
    else if(s->percentage >= 50)
    {
        s->grade[0] = 'D';
        s->grade[1] = '\0';
    }
    else
    {
        s->grade[0] = 'E';
        s->grade[1] = '\0';
    }
}

void displayResults(struct Student students[], int n)
{
    int i, j;

    printf("\n========================================\n");
    printf("          STUDENT RESULT SUMMARY\n");
    printf("========================================\n");

    for(i = 0; i < n; i++)
    {
        printf("\n----------------------------------------\n");

        printf("Name       : %s\n", students[i].name);
        printf("Roll No.   : %d\n", students[i].rollNo);

        printf("Marks      : ");

        for(j = 0; j < SUBJECTS; j++)
        {
            printf("%d ", students[i].marks[j]);
        }

        printf("\n");

        printf("Total      : %d / 500\n", students[i].total);
        printf("Percentage : %.2f%%\n", students[i].percentage);
        printf("Grade      : %s\n", students[i].grade);

        if(students[i].pass == 1)
        {
            printf("Status     : PASS\n");
        }
        else
        {
            printf("Status     : FAIL\n");
        }
    }
}

void displayClassPerformance(struct Student students[], int n)
{
    int i;
    int topper = 0;
    int passCount = 0;
    int failCount = 0;

    float sumPercentage = 0;
    float classAverage;

    for(i = 0; i < n; i++)
    {
        sumPercentage = sumPercentage + students[i].percentage;

        if(students[i].percentage > students[topper].percentage)
        {
            topper = i;
        }

        if(students[i].pass == 1)
        {
            passCount++;
        }
        else
        {
            failCount++;
        }
    }

    classAverage = sumPercentage / n;

    printf("\n========================================\n");
    printf("         CLASS PERFORMANCE REPORT\n");
    printf("========================================\n");

    printf("\nTotal Students     : %d\n", n);
    printf("Students Passed    : %d\n", passCount);
    printf("Students Failed    : %d\n", failCount);

    printf("\nClass Average      : %.2f%%\n", classAverage);

    printf("\n----------- CLASS TOPPER -----------\n");

    printf("Name               : %s\n", students[topper].name);
    printf("Roll Number        : %d\n", students[topper].rollNo);
    printf("Percentage         : %.2f%%\n",
           students[topper].percentage);
    printf("Grade              : %s\n",
           students[topper].grade);
}