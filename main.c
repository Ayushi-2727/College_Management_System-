#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#include "employee.h"
#include "courses.h"
#include "student.h"

// Global MySQL connection
MYSQL *conn;

// Function declarations
void connectDB(void);
void clearInput(void);


// DATABASE CONNECTION
void connectDB(void)
{
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        exit(1);
    }

    if (mysql_real_connect(conn,
        "127.0.0.1",
        "collegeuser",
        "college123",
        "college",
        3306,
        NULL,
        0) == NULL)
    {
        printf("Connection failed: %s\n",
               mysql_error(conn));

        mysql_close(conn);
        exit(1);
    }

    printf("\nConnected to MySQL successfully!\n");
}


// CLEAR INPUT BUFFER
void clearInput(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}


// MAIN FUNCTION
int main(void)
{
    int choice;

    // Connect to database
    connectDB();

    do
    {
        printf("\n");
        printf("====================================\n");
        printf("       COLLEGE MANAGEMENT SYSTEM    \n");
        printf("====================================\n");

        printf("1. Employee Management\n");
        printf("2. Course Management\n");
        printf("3. Student Management\n");
        printf("4. Exit\n");

        printf("====================================\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Enter a number.\n");
            clearInput();
            continue;
        }

        clearInput();

        switch (choice)
        {
            case 1:
                employeeMenu();
                break;

            case 2:
                courseMenu();
                break;

            case 3:
                studentMenu();
                break;

            case 4:
                printf("\nExiting College Management System...\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 4);


    // Close database connection
    mysql_close(conn);

    printf("\nMySQL connection closed successfully!\n");

    return 0;
}
