#include"courses.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COURSES 100

struct course
{
    int course_id;
    char name[50];
    char duration[20];
    float fees;
    int teacher_id;
};

int teacherExists(int id);
int findEmployeeIndex(int id);
extern int employeeReferences[100];

struct course c[MAX_COURSES];
int courseCount = 0;
int courseReferences[MAX_COURSES] = {0};

void courseClearInput()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void courseReadLine(char str[], int size)
{
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

int findCourseIndex(int id)
{
    for (int i = 0; i < courseCount; i++)
    {
        if (c[i].course_id == id)
            return i;
    }
    return -1;
}

int courseExists(int id)
{
    return findCourseIndex(id) != -1;
}

void addCourse()
{
    if (courseCount == MAX_COURSES)
    {
        printf("Course limit reached!\n");
        return;
    }

    struct course temp;

    printf("Enter Course ID: ");
    scanf("%d", &temp.course_id);
    courseClearInput();

    if (temp.course_id <= 0 || courseExists(temp.course_id))
    {
        printf("Invalid or duplicate Course ID!\n");
        return;
    }

    printf("Enter Course Name: ");
    courseReadLine(temp.name, sizeof(temp.name));

    printf("Enter Duration: ");
    courseReadLine(temp.duration, sizeof(temp.duration));

    printf("Enter Fees: ");
    scanf("%f", &temp.fees);
    courseClearInput();

    if (temp.fees < 0)
    {
        printf("Invalid fees!\n");
        return;
    }

    printf("Enter Teacher ID: ");
    scanf("%d", &temp.teacher_id);
    courseClearInput();

    if (!teacherExists(temp.teacher_id))
    {
        printf("Teacher does not exist!\n");
        return;
    }

    int teacherIndex = findEmployeeIndex(temp.teacher_id);
    employeeReferences[teacherIndex]++;

    c[courseCount] = temp;
    courseReferences[courseCount] = 0;
    courseCount++;

    printf("Course added successfully!\n");
}

void displayCourseHeader()
{
    printf("\n%-10s %-20s %-15s %-10s %-12s\n",
           "Course ID", "Name", "Duration", "Fees", "Teacher ID");
}

void displayCourse(struct course record)
{
    printf("%-10d %-20s %-15s %-10.2f %-12d\n",
           record.course_id,
           record.name,
           record.duration,
           record.fees,
           record.teacher_id);
}

void viewCourses()
{
    if (courseCount == 0)
    {
        printf("No courses available!\n");
        return;
    }

    displayCourseHeader();

    for (int i = 0; i < courseCount; i++)
        displayCourse(c[i]);
}

void searchCourse()
{
    int id;

    printf("Enter Course ID to search: ");
    scanf("%d", &id);
    courseClearInput();

    int index = findCourseIndex(id);

    if (index == -1)
    {
        printf("Course not found!\n");
        return;
    }

    displayCourseHeader();
    displayCourse(c[index]);
}

void updateCourse()
{
    int id;

    printf("Enter Course ID to update: ");
    scanf("%d", &id);
    courseClearInput();

    int index = findCourseIndex(id);

    if (index == -1)
    {
        printf("Course not found!\n");
        return;
    }

    struct course temp = c[index];

    printf("Enter New Course ID: ");
    scanf("%d", &temp.course_id);
    courseClearInput();

    int duplicateIndex = findCourseIndex(temp.course_id);

    if (temp.course_id <= 0 ||
        (duplicateIndex != -1 && duplicateIndex != index))
    {
        printf("Invalid or duplicate Course ID!\n");
        return;
    }

    printf("Enter New Course Name: ");
    courseReadLine(temp.name, sizeof(temp.name));

    printf("Enter New Duration: ");
    courseReadLine(temp.duration, sizeof(temp.duration));

    printf("Enter New Fees: ");
    scanf("%f", &temp.fees);
    courseClearInput();

    if (temp.fees < 0)
    {
        printf("Invalid fees!\n");
        return;
    }

    printf("Enter New Teacher ID: ");
    scanf("%d", &temp.teacher_id);
    courseClearInput();

    if (!teacherExists(temp.teacher_id))
    {
        printf("Teacher does not exist!\n");
        return;
    }

    if (temp.teacher_id != c[index].teacher_id)
    {
        int oldTeacherIndex = findEmployeeIndex(c[index].teacher_id);
        int newTeacherIndex = findEmployeeIndex(temp.teacher_id);

        if (oldTeacherIndex != -1)
            employeeReferences[oldTeacherIndex]--;

        employeeReferences[newTeacherIndex]++;
    }

    c[index] = temp;

    printf("Course updated successfully!\n");
}

void deleteCourse()
{
    int id;

    printf("Enter Course ID to delete: ");
    scanf("%d", &id);
    courseClearInput();

    int index = findCourseIndex(id);

    if (index == -1)
    {
        printf("Course not found!\n");
        return;
    }

    if (courseReferences[index] > 0)
    {
        printf("Cannot delete! Students are enrolled in this course.\n");
        return;
    }

    int teacherIndex = findEmployeeIndex(c[index].teacher_id);

    if (teacherIndex != -1)
        employeeReferences[teacherIndex]--;

    for (int i = index; i < courseCount - 1; i++)
    {
        c[i] = c[i + 1];
        courseReferences[i] = courseReferences[i + 1];
    }

    courseCount--;
    courseReferences[courseCount] = 0;

    printf("Course deleted successfully!\n");
}

void courseMenu()
{
    int choice;

    do
    {
        printf("\n===== COURSE MANAGEMENT =====\n");
        printf("1. Add Course\n");
        printf("2. View Courses\n");
        printf("3. Search Course\n");
        printf("4. Update Course\n");
        printf("5. Delete Course\n");
        printf("6. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);
        courseClearInput();

        switch (choice)
        {
            case 1: addCourse(); break;
            case 2: viewCourses(); break;
            case 3: searchCourse(); break;
            case 4: updateCourse(); break;
            case 5: deleteCourse(); break;
            case 6: printf("Exiting Course Management!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 6);
}