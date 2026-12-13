#include "student.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>
extern MYSQL *conn;
int findCourseIndex(int id);
int checkCourseExists(int id);
extern int courseReferences[100];

struct Student s[MAX];
int count = 0;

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

int findStudent(int id)
{
    for (int i = 0; i < count; i++)
    {
        if (s[i].id == id)
            return i;
    }
    return -1;
}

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
        if (!checkCourseExists(courseId))
        {
            printf("Course does not exist!\n");
            continue;
        }
        return courseId;
    }
}

int checkCourseExists(int id)
{
    char query[200];

    snprintf(query, sizeof(query),
             "SELECT course_id FROM course WHERE course_id = %d", id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Course checking error: %s\n", mysql_error(conn));
        return 0;
    }

    MYSQL_RES *result = mysql_store_result(conn);

    if (result == NULL)
        return 0;

    int exists = (mysql_num_rows(result) > 0);

    mysql_free_result(result);

    return exists;
}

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

    char escapedName[sizeof(temp.name) * 2 + 1];
    char escapedPhone[sizeof(temp.phone) * 2 + 1];
    char query[1024];

    mysql_real_escape_string(conn, escapedName, temp.name,
                             strlen(temp.name));

    mysql_real_escape_string(conn, escapedPhone, temp.phone,
                             strlen(temp.phone));

    snprintf(query, sizeof(query),
             "INSERT INTO student (student_id, name, phone, year, course_id) "
             "VALUES (%d, '%s', '%s', %d, %d)",
             temp.id, escapedName, escapedPhone,
             temp.year, temp.courseId);

    if (mysql_query(conn, query) != 0)
    {
        printf("Student insertion failed: %s\n", mysql_error(conn));
        return;
    }

    int courseIndex = findCourseIndex(temp.courseId);
    s[count] = temp;
    if (courseIndex != -1)
    courseReferences[courseIndex]++;
    count++;
    printf("\nStudent inserted successfully!\n");
}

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

void displayStudent(struct Student record)
{
    printf("%-20s %-10d %-16s %-10d %-12d\n",
           record.name,
           record.id,
           record.phone,
           record.year,
           record.courseId);
}

void viewStudents()
{
    MYSQL_RES *result;
    MYSQL_ROW row;
    if (mysql_query(conn,
        "SELECT id, name, phone, year, courseId FROM student") != 0)
    {
        printf("Error viewing students: %s\n", mysql_error(conn));
        return;
    }
    result = mysql_store_result(conn);
    if (result == NULL)
    {
        printf("Error reading student data!\n");
        return;
    }
    if (mysql_num_rows(result) == 0)
    {
        printf("No student records available!\n");
        mysql_free_result(result);
        return;
    }
    displayStudentHeader();
    while ((row = mysql_fetch_row(result)) != NULL)
    {
        printf("%-20s %-10s %-16s %-10s %-12s\n",
               row[1], row[0], row[2], row[3], row[4]);
    }
    printf("--------------------------------------------------------------------\n");
    mysql_free_result(result);
}

void searchStudent()
{
    int id;
    printf("Enter Student ID to search: ");
    id = readStudentID();
    char query[200];

    snprintf(query, sizeof(query),
             "SELECT id, name, phone, year, courseId "
             "FROM student WHERE id = %d", id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Student search error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *result = mysql_store_result(conn);
    MYSQL_ROW row;

    if (result == NULL)
    {
        printf("Error reading student data!\n");
        return;
    }

    row = mysql_fetch_row(result);

    if (row == NULL)
    {
        printf("Student not found!\n");
        mysql_free_result(result);
        return;
    }

    printf("\nStudent Found!\n");

    displayStudentHeader();

    printf("%-20s %-10s %-16s %-10s %-12s\n",
           row[1], row[0], row[2], row[3], row[4]);

    printf("--------------------------------------------------------------------\n");

    mysql_free_result(result);
}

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
    char escapedName[sizeof(temp.name) * 2 + 1];
    char escapedPhone[sizeof(temp.phone) * 2 + 1];
    char query[1024];

    mysql_real_escape_string(conn, escapedName, temp.name,
                             strlen(temp.name));

    mysql_real_escape_string(conn, escapedPhone, temp.phone,
                             strlen(temp.phone));

    snprintf(query, sizeof(query),
             "UPDATE student SET name = '%s', phone = '%s', "
             "year = %d, courseId = %d WHERE id = %d",
             escapedName, escapedPhone,
             temp.year, temp.courseId, id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Student update failed: %s\n", mysql_error(conn));
        return;
    }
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
    char query[200];

    snprintf(query, sizeof(query),
             "DELETE FROM student WHERE id = %d", id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Student deletion failed: %s\n", mysql_error(conn));
        return;
    }

    int courseIndex = findCourseIndex(s[index].courseId);

    if (courseIndex != -1)
        courseReferences[courseIndex]--;
    for (int i = index; i < count - 1; i++)
    {
        s[i] = s[i + 1];
    }
    count--;
    memset(&s[count], 0, sizeof(s[count]));

    printf("\nStudent deleted successfully!\n");
}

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