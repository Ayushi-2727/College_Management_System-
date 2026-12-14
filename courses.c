#include "courses.h"
#include <stdio.h>
#include <string.h>
#include <mysql.h>
#define MAX_COURSES 100
extern MYSQL *conn;

struct course
{
    int course_id;
    char name[50];
    char duration[20];
    float fees;
    int teacher_id;
};

int teacherExists(int id); //checks whether the given teacher ID exists
int findEmployeeIndex(int id); //finds the position of an employee in the employee array

extern int employeeReferences[100]; //Tracks how many courses are assigned to each employee

int n = 0; //Tracks the current number of courses
struct course c[MAX_COURSES];
int courseReferences[MAX_COURSES] = {0}; //Tracks how many students are enrolled in each course

void clearInput()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void readline(char str[], int size)
{
    if (fgets(str, size, stdin) == NULL) 
    {
        str[0] = '\0'; 
        return;
    }

    int i = 0;

    while (str[i] != '\0' && str[i] != '\n')
    {
        i++;
    }

    if (str[i] == '\n') // checks whether newline is present
    {
        str[i] = '\0'; // replaces newline with string ending
    }
    else
    {
        courseClearInput(); // clears remaining input
    }
}

int findCourseIndex(int id)
{
    for (int i = 0; i < n; i++)
    {
        if (c[i].course_id == id)
            return i;
    }
    return -1;
}

void data()
{
    if (n == MAX_COURSES)
    {
        printf("\nCourse limit reached!");
        return;
    }
    struct course temp;

    printf("Enter course ID: ");
    scanf("%d", &temp.course_id);
    clearInput();

    if (temp.course_id <= 0 || findCourseIndex(temp.course_id) != -1)
    {
        printf("\nInvalid or duplicate Course ID!");
        return;
    }

    printf("Enter course name: ");
    readline(temp.name, 50);

    printf("Enter duration of the course: ");
    readline(temp.duration, 20);

    printf("Enter course fees: ");
    scanf("%f", &temp.fees);
    clearInput();

    if (temp.fees < 0)
    {
        printf("\nInvalid fees!");
        return;
    }

    printf("Enter teacher ID: ");
    scanf("%d", &temp.teacher_id);
    clearInput();

    if (!teacherExists(temp.teacher_id)) // checks whether the employee ID exists as a teacher
    {
        printf("\nTeacher not found!");
        return;
    }

    int teacherIndex = findEmployeeIndex(temp.teacher_id);
    if (teacherIndex == -1)
    {
        printf("\nTeacher not found!");
        return;
    }

    char query[500];

    snprintf(query,
        "INSERT INTO course (course_id, name, duration, fees, teacher_id) "
        "VALUES (%d, '%s', '%s', %.2f, %d)",
        temp.course_id, temp.name, temp.duration,
        temp.fees, temp.teacher_id);

    if (mysql_query(conn, query)) // sends the SQL query to MySQL
    {
        printf("\nMySQL Error: %s", mysql_error(conn));
        return;
    }

    employeeReferences[teacherIndex]++;

    c[n] = temp;
    courseReferences[n] = 0;
    n++;

    printf("\nCourse added successfully!");
}

void displayHeader()
{
    printf("\n");
    printf("----------------------------------------------------------------\n");

    printf("%-10s %-20s %-10s %-10s %-10s\n","Course ID", "Course Name", "Duration", "Fees", "Teacher ID");

    printf("----------------------------------------------------------------\n");
}

void displayRow(int i)
{
    printf("%-10d %-20s %-10s %-10.2f %-10d\n",
           c[i].course_id,
           c[i].name,
           c[i].duration,
           c[i].fees,
           c[i].teacher_id);
}

void viewData()
{
    MYSQL_RES *res; // Stores the result returned by a MySQL SELECT query
    MYSQL_ROW row; // Stores one row of the retrieved result at a time

    if (mysql_query(conn, "SELECT * FROM course"))
    {
        printf("\nMySQL Error: %s", mysql_error(conn));
        return;
    }
    res = mysql_store_result(conn); // returns NULL, something went wrong while retrieving the result
    if (res == NULL)
    {
        printf("\nMySQL Error: %s", mysql_error(conn));
        return;
    }
    if (mysql_num_rows(res) == 0) // returns the number of records retrieved
    {
        printf("\nNo Courses Available!");
        mysql_free_result(res); // releases the memory used to store the retrieved database results
        return;
    }
    displayHeader();
    while ((row = mysql_fetch_row(res))) // retrieves one row from the result at a time
    {
        printf("%-10s %-20s %-10s %-10s %-10s\n",
               row[0], row[1], row[2], row[3], row[4]);
    }

    printf("----------------------------------------------------------------\n");

    mysql_free_result(res);
}

void searchCourse()
{
    int id;
    int found = 0;

    printf("\nEnter Course ID: ");
    scanf("%d", &id);
    clearInput();

    char query[200];
    snprintf(query, "SELECT * FROM course WHERE course_id = %d", id);
    if (mysql_query(conn, query))
    {
        printf("\nMySQL Error: %s", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    MYSQL_ROW row;

    if (res == NULL)
    {
        printf("\nMySQL Error: %s", mysql_error(conn));
        return;
    }
    while ((row = mysql_fetch_row(res)))
    {
        printf("\nCourse Details\n");
        displayHeader();
        printf("%-10s %-20s %-10s %-10s %-10s\n",
               row[0], row[1], row[2], row[3], row[4]);
        found = 1;
    }
    if (found == 0)
    {
        printf("\nCourse not found!");
    }
    mysql_free_result(res);
}

void update()
{
    int id, i, found = 0;
    char ch;

    printf("Enter Course ID: ");
    scanf("%d", &id);
    clearInput();

    for (i = 0; i < n; i++)
    {
        if (c[i].course_id == id)
        {
            found = 1;
            struct course temp = c[i];

            printf("\n1. Update course ID (y/n): ");
            scanf(" %c", &ch);
            clearInput();
            if (ch == 'y')
            {
                printf("Enter new course ID: ");
                scanf("%d", &temp.course_id);
                clearInput();
                int index = findCourseIndex(temp.course_id);
                if (temp.course_id <= 0 || (index != -1 && index != i))
                {
                    printf("\nInvalid or duplicate Course ID!");
                    return;
                }
            }

            printf("\n2. Update course name (y/n): ");
            scanf(" %c", &ch);
            clearInput();
            if (ch == 'y')
            {
                printf("Enter new course name: ");
                readline(temp.name, 50);
            }

            printf("\n3. Update duration (y/n): ");
            scanf(" %c", &ch);
            clearInput();
            if (ch == 'y')
            {
                printf("Enter new duration for the course: ");
                readline(temp.duration, 20);
            }

            printf("\n4. Update fees (y/n): ");
            scanf(" %c", &ch);
            clearInput();
            if (ch == 'y')
            {
                printf("Enter new fees: ");
                scanf("%f", &temp.fees);
                clearInput();

                if (temp.fees < 0)
                {
                    printf("\nInvalid fees!");
                    return;
                }
            }

            printf("\n5. Update teacher ID (y/n): ");
            scanf(" %c", &ch);
            clearInput();
            if (ch == 'y')
            {
                printf("Enter new teacher ID: ");
                scanf("%d", &temp.teacher_id);
                clearInput();
                if (!teacherExists(temp.teacher_id))
                {
                    printf("\nTeacher not found!");
                    return;
                }
            }

            if (temp.teacher_id != c[i].teacher_id)
            {
                int oldTeacherIndex = findEmployeeIndex(c[i].teacher_id);
                int newTeacherIndex = findEmployeeIndex(temp.teacher_id);

                if (newTeacherIndex == -1)
                {
                    printf("\nTeacher not found!");
                    return;
                }

                if (oldTeacherIndex != -1)
                    employeeReferences[oldTeacherIndex]--;

                employeeReferences[newTeacherIndex]++;
            }

            char query[600];

            snprintf(query,
                "UPDATE course SET course_id=%d, name='%s', "
                "duration='%s', fees=%.2f, teacher_id=%d "
                "WHERE course_id=%d",
                temp.course_id, temp.name, temp.duration,
                temp.fees, temp.teacher_id, id);

            if (mysql_query(conn, query))
            {
                printf("\nMySQL Error: %s", mysql_error(conn));
                return;
            }

            c[i] = temp;

            printf("\nCourse Updated Successfully.");
            return;
        }
    }

    if (found == 0)
    {
        printf("\nCourse not found!");
    }
}

void delete()
{
    int id, found = 0;

    printf("Enter Course ID: ");
    scanf("%d", &id);
    clearInput();

    for (int i = 0; i < n; i++)
    {
        if (c[i].course_id == id)
        {
            found = 1;

            if (courseReferences[i] > 0)
            {
                printf("\nCannot delete! Students are enrolled in this course.");
                return;
            }

            char query[200];

            snprintf(query, "DELETE FROM course WHERE course_id = %d", id);

            if (mysql_query(conn, query))
            {
                printf("\nMySQL Error: %s", mysql_error(conn));
                return;
            }

            int teacherIndex = findEmployeeIndex(c[i].teacher_id);

            if (teacherIndex != -1)
                employeeReferences[teacherIndex]--;

            for (int j = i; j < n - 1; j++)
            {
                c[j] = c[j + 1];
                courseReferences[j] = courseReferences[j + 1];
            }

            n--;
            courseReferences[n] = 0;

            printf("\nCourse Details deleted successfully.");
            break;
        }
    }

    if (found == 0)
    {
        printf("\nCourse not found!");
    }
}

void courseMenu()
{
    int choice;
    do
    {
        printf("\n====== COURSE MANAGEMENT ======\n");
        printf("\n1. Add course details");
        printf("\n2. Display course details");
        printf("\n3. Search course details");
        printf("\n4. Update course details");
        printf("\n5. Delete course details");
        printf("\n6. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice)
        {
            case 1:
                data();
                break;

            case 2:
                viewData();
                break;

            case 3:
                searchCourse();
                break;

            case 4:
                update();
                break;

            case 5:
                delete();
                break;

            case 6:
                printf("\nExiting Course Management.....");
                break;

            default:
                printf("\nInvalid Choice!");
        }
    } while (choice != 6);
}