#include "student.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Course functions and references
int findCourseIndex(int id);
extern int courseReferences[100];

// Student database
struct Student s[MAX];
int count = 0;


// INPUT HANDLING FUNCTIONS

void studentClearInput()
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);
}

void studentReadLine(char str[], int size)
{
    if (fgets(str, size, stdin) == NULL)
    {
        str[0] = '\0';
        return;
    }

    str[strcspn(str, "\n")] = '\0';

    if (strlen(str) == size - 1 && str[strlen(str) - 1] != '\n')
        studentClearInput();
}

int studentReadInteger(const char *message)
{
    int value;

    while (1)
    {
        printf("%s", message);

        if (scanf("%d", &value) == 1)
        {
            studentClearInput();
            return value;
        }

        printf("Invalid input! Enter a number.\n");

        if (feof(stdin))
            exit(0);

        studentClearInput();
    }
}


// FIND STUDENT

int findStudent(int id)
{
    for (int i = 0; i < count; i++)
    {
        if (s[i].id == id)
            return i;
    }

    return -1;
}


// VALIDATE STUDENT ID

int readStudentID()
{
    int id;

    do
    {
        id = studentReadInteger("Enter Student ID: ");

        if (id <= 0)
            printf("Invalid Student ID!\n");

    } while (id <= 0);

    return id;
}


// VALIDATE STUDENT NAME

void readStudentName(char name[], int size)
{
    do
    {
        printf("Enter Student Name: ");
        studentReadLine(name, size);

        if (strlen(name) == 0)
            printf("Name cannot be empty!\n");

    } while (strlen(name) == 0);
}


// VALIDATE ACADEMIC YEAR

int readStudentYear()
{
    int year;

    do
    {
        year = studentReadInteger("Enter Academic Year (1-4): ");

        if (year < 1 || year > 4)
            printf("Invalid Year! Enter between 1 and 4.\n");

    } while (year < 1 || year > 4);

    return year;
}


// VALIDATE COURSE ID

int readStudentCourseID()
{
    int courseId;

    while (1)
    {
        courseId = studentReadInteger("Enter Course ID: ");

        if (courseId <= 0)
        {
            printf("Invalid Course ID!\n");
            continue;
        }

        if (findCourseIndex(courseId) == -1)
        {
            printf("Course does not exist!\n");
            continue;
        }

        return courseId;
    }
}


// INSERT STUDENT

void insertStudent()
{
    if (count >= MAX)
    {
        printf("Student database is full!\n");
        return;
    }

    struct Student temp;

    printf("\n===== INSERT STUDENT =====\n");

    temp.id = readStudentID();

    if (findStudent(temp.id) != -1)
    {
        printf("Student ID already exists!\n");
        return;
    }

    readStudentName(temp.name, sizeof(temp.name));

    printf("Enter Phone Number: ");
    studentReadLine(temp.phone, sizeof(temp.phone));

    temp.year = readStudentYear();

    temp.courseId = readStudentCourseID();

    int courseIndex = findCourseIndex(temp.courseId);

    s[count] = temp;

    courseReferences[courseIndex]++;

    count++;

    printf("\nStudent inserted successfully!\n");
}


// DISPLAY STUDENT HEADER

void displayStudentHeader()
{
    printf("\n--------------------------------------------------------------------\n");

    printf("%-20s %-10s %-16s %-10s %-12s\n",
           "Student Name",
           "ID",
           "Phone",
           "Year",
           "Course ID");

    printf("--------------------------------------------------------------------\n");
}


// DISPLAY ONE STUDENT

void displayStudent(struct Student record)
{
    printf("%-20s %-10d %-16s %-10d %-12d\n",
           record.name,
           record.id,
           record.phone,
           record.year,
           record.courseId);
}


// VIEW STUDENTS

void viewStudents()
{
    if (count == 0)
    {
        printf("No student records available!\n");
        return;
    }

    displayStudentHeader();

    for (int i = 0; i < count; i++)
    {
        displayStudent(s[i]);
    }

    printf("--------------------------------------------------------------------\n");
}


// SEARCH STUDENT

void searchStudent()
{
    int id;

    printf("Enter Student ID to search: ");
    id = readStudentID();

    int index = findStudent(id);

    if (index == -1)
    {
        printf("Student not found!\n");
        return;
    }

    printf("\nStudent Found!\n");

    displayStudentHeader();
    displayStudent(s[index]);

    printf("--------------------------------------------------------------------\n");
}


// UPDATE STUDENT

void updateStudent()
{
    int id;

    printf("Enter Student ID to update: ");
    id = readStudentID();

    int index = findStudent(id);

    if (index == -1)
    {
        printf("Student not found!\n");
        return;
    }

    struct Student temp = s[index];

    char answer;

    printf("\n===== UPDATE STUDENT =====\n");

    printf("Do you want to update Name? (Y/N): ");
    scanf(" %c", &answer);
    studentClearInput();

    if (answer == 'Y' || answer == 'y')
        readStudentName(temp.name, sizeof(temp.name));


    printf("Do you want to update Phone Number? (Y/N): ");
    scanf(" %c", &answer);
    studentClearInput();

    if (answer == 'Y' || answer == 'y')
    {
        printf("Enter New Phone Number: ");
        studentReadLine(temp.phone, sizeof(temp.phone));
    }


    printf("Do you want to update Academic Year? (Y/N): ");
    scanf(" %c", &answer);
    studentClearInput();

    if (answer == 'Y' || answer == 'y')
        temp.year = readStudentYear();


    printf("Do you want to update Course ID? (Y/N): ");
    scanf(" %c", &answer);
    studentClearInput();

    if (answer == 'Y' || answer == 'y')
        temp.courseId = readStudentCourseID();


    // Update course references if course changed

    if (temp.courseId != s[index].courseId)
    {
        int oldCourseIndex = findCourseIndex(s[index].courseId);
        int newCourseIndex = findCourseIndex(temp.courseId);

        if (oldCourseIndex != -1)
            courseReferences[oldCourseIndex]--;

        courseReferences[newCourseIndex]++;
    }

    s[index] = temp;

    printf("\nStudent updated successfully!\n");

    displayStudentHeader();
    displayStudent(s[index]);

    printf("--------------------------------------------------------------------\n");
}

void deleteStudent()
{
    int id;

    printf("Enter Student ID to delete: ");
    id = readStudentID();

    int index = findStudent(id);

    if (index == -1)
    {
        printf("Student not found!\n");
        return;
    }

    // Decrease course reference

    int courseIndex = findCourseIndex(s[index].courseId);

    if (courseIndex != -1)
        courseReferences[courseIndex]--;

    // Shift student records

    for (int i = index; i < count - 1; i++)
    {
        s[i] = s[i + 1];
    }

    count--;

    memset(&s[count], 0, sizeof(s[count]));

    printf("\nStudent deleted successfully!\n");
}


// STUDENT MENU

void studentMenu()
{
    int choice;

    do
    {
        printf("\n===== STUDENT MANAGEMENT =====\n");
        printf("1. Insert Student\n");
        printf("2. View Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");

        choice = studentReadInteger("Enter choice: ");

        switch (choice)
        {
            case 1:
                insertStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                printf("Exiting Student Management!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 6);
}