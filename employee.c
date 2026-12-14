#include "employee.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<mysql.h>

#define MAX_EMPLOYEES 100
extern MYSQL *conn;


struct employee
{
    int emp_id;
    char name[50];
    char designation[30];
    float salary;
};

struct employee e[MAX_EMPLOYEES];
int employeeCount = 0;


int employeeReferences[MAX_EMPLOYEES] = {0};

void employeeClearInput()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void employeeReadLine(char str[], int size)
{
    if (fgets(str, size, stdin) == NULL)
    {
        str[0] = '\0';
        return;
    }
    str[strcspn(str, "\n")] = '\0';
}

int findEmployeeIndex(int id)
{
    for (int i = 0; i < employeeCount; i++)
    {
        if (e[i].emp_id == id)
            return i;
    }
    return -1;
}

int employeeExists(int id)
{
    return findEmployeeIndex(id) != -1;
}

int teacherExists(int id)
{
    return employeeExists(id);
}
void loadEmployees( )  {
    MYSQL_RES *result;
    MYSQL_ROW row;

    if (mysql_query(conn, "SELECT emp_id, name, designation, salary FROM employee") != 0)  {
        printf("Employee loading error: %s\n", mysql_error(conn));
        return;
    }
    result = mysql_store_result(conn);
    if (result == NULL)  {
        printf("Error reading employee data!\n");
        return;
    }
    employeeCount = 0;
    while ((row = mysql_fetch_row(result)) != NULL && employeeCount < MAX_EMPLOYEES)  {
        e[employeeCount].emp_id = atoi(row[0]);

        strcpy(e[employeeCount].name, row[1] ? row[1] : "");
        strcpy(e[employeeCount].designation, row[2] ? row[2] : "");
        e[employeeCount].salary = row[3] ? atof(row[3]) : 0;

        employeeReferences[employeeCount] = 0;
        employeeCount++;
    }
    mysql_free_result(result);
    printf("Employees loaded successfully!\n");
}

void addEmployee()
{
    if (employeeCount == MAX_EMPLOYEES)
    {
        printf("Employee limit reached!\n");
        return;
    }

    struct employee temp;

    printf("Enter Employee ID: ");
    scanf("%d", &temp.emp_id);
    employeeClearInput();

    if (temp.emp_id <= 0 || employeeExists(temp.emp_id))
    {
        printf("Invalid or duplicate Employee ID!\n");
        return;
    }

    printf("Enter Employee Name: ");
    employeeReadLine(temp.name, sizeof(temp.name));

    printf("Enter Designation: ");
    employeeReadLine(temp.designation, sizeof(temp.designation));

    printf("Enter Salary: ");
    scanf("%f", &temp.salary);
    employeeClearInput();

    if (temp.salary < 0)
    {
        printf("Invalid salary!\n");
        return;
    }

    char escapedName[101];
    char escapedDesignation[61];
    char query[512];

    mysql_real_escape_string(conn, escapedName, temp.name, strlen(temp.name));
    mysql_real_escape_string(conn, escapedDesignation, temp.designation, strlen(temp.designation));
    sprintf(query, "INSERT INTO employee(emp_id, name, designation, salary)" "VALUES (%d, '%s', '%s', %f)", temp.emp_id, escapedName, escapedDesignation, temp.salary);
    
    if (mysql_query(conn, query) != 0)  {
        printf("Employee insertion failed : %s\n", mysql_error(conn));
        return;
    }

    e[employeeCount] = temp;
    employeeReferences[employeeCount] = 0;
    employeeCount++;

    printf("Employee added successfully!\n");
}

void displayEmployeeHeader()
{
    printf("\n%-12s %-20s %-15s %-10s\n",
           "Employee ID", "Name", "Designation", "Salary");
}

void displayEmployee(struct employee record)
{
    printf("%-12d %-20s %-15s %-10.2f\n",
           record.emp_id,
           record.name,
           record.designation,
           record.salary);
}

void viewEmployees()
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    if (mysql_query(conn, "SELECT emp_id, name, designation, salary FROM employee") != 0)  {
        printf("Error viewing employees: %s\n", mysql_error(conn));
        return;
    }
    result = mysql_store_result(conn);
    if (result == NULL)  {
        printf("Error reading employee data!\n");
        return;
    }
    if (mysql_num_rows(result) == 0)  {
        printf("No employees available!\n");
        mysql_free_result(result);
        return;
    }

    displayEmployeeHeader( );

    while ((row = mysql_fetch_row(result)) != NULL)   {
        printf("%-12s %-20s %-15s %-10s\n", row[0], row[1], row[2], row[3]);
    }

    mysql_free_result(result);
}

void searchEmployee()
{
    int id;

    printf("Enter Employee ID to search: ");
    scanf("%d", &id);
    employeeClearInput();

    char query[200];

    sprintf(query, "SELECT emp_id, name, designation, salary " "FROM employee WHERE emp_id = %d", id);
    if(mysql_query(conn, query) != 0)  {
        printf("Search error : %s\n", mysql_error(conn));
    }
    MYSQL_RES * result = mysql_store_result(conn);
    MYSQL_ROW row;

    if (result == NULL)  {
        printf("Error reading employee data!\n");
        return;
    }
    row = mysql_fetch_row(result);
    if (row == NULL) {
        printf("employee not found!\n");
        mysql_free_result(result);
        return;
    }
    displayEmployeeHeader( );
    printf("%-12s %-20s %-15s %-10s\n", row[0], row[1], row[2], row[3]);
    mysql_free_result(result);
}

void updateEmployee()
{
    int id;

    printf("Enter Employee ID to update: ");
    scanf("%d", &id);
    employeeClearInput();

    int index = findEmployeeIndex(id);

    if (index == -1)
    {
        printf("Employee not found!\n");
        return;
    }

    struct employee temp = e[index];

    printf("Enter New Employee ID: ");
    scanf("%d", &temp.emp_id);
    employeeClearInput();

    int duplicateIndex = findEmployeeIndex(temp.emp_id);

    if (temp.emp_id <= 0 ||
        (duplicateIndex != -1 && duplicateIndex != index))
    {
        printf("Invalid or duplicate Employee ID!\n");
        return;
    }

    /* agar ye teacher kisi course me assigned hai to ID badal nahi sakte */
    if (temp.emp_id != e[index].emp_id && employeeReferences[index] > 0)
    {
        printf("Cannot change ID! This teacher is assigned to courses.\n");
        return;
    }

    printf("Enter New Name: ");
    employeeReadLine(temp.name, sizeof(temp.name));

    printf("Enter New Designation: ");
    employeeReadLine(temp.designation, sizeof(temp.designation));

    printf("Enter New Salary: ");
    scanf("%f", &temp.salary);
    employeeClearInput();

    if (temp.salary < 0)
    {
        printf("Invalid salary!\n");
        return;
    }

    char escapedName[101];
    char escapedDesignation[61];
    char query[512];

    mysql_real_escape_string(conn, escapedName, temp.name, strlen(temp.name));
    mysql_real_escape_string(conn, escapedDesignation, temp.designation, strlen(temp.designation));
    sprintf(query, "UPDATE employee SET emp_id = %d, name = '%s', " "designation = '%s', salary = %f WHERE emp_id = %d", temp.emp_id, escapedName, escapedDesignation, temp.salary, id);
    if (mysql_query(conn, query) != 0)  {
        printf("Employee update failed : %s\n", mysql_error(conn));
        return;
    }

    e[index] = temp;

    printf("Employee updated successfully!\n");
}

void deleteEmployee()
{
    int id;

    printf("Enter Employee ID to delete: ");
    scanf("%d", &id);
    employeeClearInput();

    int index = findEmployeeIndex(id);

    if (index == -1)
    {
        printf("Employee not found!\n");
        return;
    }

    if (employeeReferences[index] > 0)
    {
        printf("Cannot delete! This teacher is assigned to courses.\n");
        return;
    }
    char query[200];
    sprintf(query, "DELETE FROM employee WHERE emp_id = %d", id);
    if (mysql_query(conn, query) != 0)  {
        printf("Employee deletion failed : %s\n", mysql_error(conn));
        return;
    }

    for (int i = index; i < employeeCount - 1; i++)
    {
        e[i] = e[i + 1];
        employeeReferences[i] = employeeReferences[i + 1];
    }

    employeeCount--;
    employeeReferences[employeeCount] = 0;

    printf("Employee deleted successfully!\n");
}

void employeeMenu()
{
    int choice;

    do
    {
        printf("\n===== EMPLOYEE MANAGEMENT =====\n");
        printf("1. Add Employee\n");
        printf("2. View Employees\n");
        printf("3. Search Employee\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("6. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);
        employeeClearInput();

        switch (choice)
        {
            case 1: addEmployee(); break;
            case 2: viewEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 6: printf("Exiting Employee Management!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 6);
}