
#include "employee.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_EMPLOYEES 100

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
    if (employeeCount == 0)
    {
        printf("No employees available!\n");
        return;
    }

    displayEmployeeHeader();

    for (int i = 0; i < employeeCount; i++)
        displayEmployee(e[i]);
}

void searchEmployee()
{
    int id;

    printf("Enter Employee ID to search: ");
    scanf("%d", &id);
    employeeClearInput();

    int index = findEmployeeIndex(id);

    if (index == -1)
    {
        printf("Employee not found!\n");
        return;
    }

    displayEmployeeHeader();
    displayEmployee(e[index]);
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
