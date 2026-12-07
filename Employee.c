#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 100

struct Employee
{
    int id;
    char name[51];
    int dept_id;
    char address[101];
    char post[31];
    int age;
    int salary;
    char phone[11];
};

struct Employee employees[MAX_EMPLOYEES];

int employeeCount = 0;
int employeeReferences[MAX_EMPLOYEES] = {0};


// Find Employee Index

int findEmployeeIndex(int id)
{
    for (int i = 0; i < employeeCount; i++)
    {
        if (employees[i].id == id)
        {
            return i;
        }
    }

    return -1;
}


// Check Teacher Exists

int teacherExists(int id)
{
    return findEmployeeIndex(id) != -1;
}


// Add Employee

void addEmployee()
{
    struct Employee record;

    if (employeeCount >= MAX_EMPLOYEES)
    {
        printf("Employee array is full!\n");
        return;
    }

    printf("Enter Employee ID: ");
    record.id = readNumber();

    if (record.id <= 0)
    {
        printf("ID must be positive!\n");
        return;
    }

    if (findEmployeeIndex(record.id) != -1)
    {
        printf("Employee ID already exists!\n");
        return;
    }

    printf("Enter Name: ");
    readLine(record.name, sizeof(record.name));

    printf("Enter Department ID: ");
    record.dept_id = readNumber();

    if (!departmentExists(record.dept_id))
    {
        printf("Department ID does not exist!\n");
        return;
    }

    printf("Enter Address: ");
    readLine(record.address, sizeof(record.address));

    printf("Enter Post: ");
    readLine(record.post, sizeof(record.post));

    printf("Enter Age: ");
    record.age = readNumber();

    printf("Enter Salary: ");
    record.salary = readNumber();

    printf("Enter Phone Number: ");
    readLine(record.phone, sizeof(record.phone));

    departmentReferences[
        findDepartmentIndex(record.dept_id)
    ]++;

    employeeReferences[employeeCount] = 0;

    employees[employeeCount] = record;
    employeeCount++;

    printf("Employee added successfully!\n");
}


// Print Employee Table Header

void printEmployeeHeader()
{
    printf("\n%-8s %-50s %-13s %-100s %-30s %-5s %-10s %-12s\n",
           "ID",
           "Name",
           "Department ID",
           "Address",
           "Post",
           "Age",
           "Salary",
           "Phone");

    for (int i = 0; i < 235; i++)
    {
        printf("-");
    }

    printf("\n");
}


// Print Individual Employee

void printEmployee(struct Employee record)
{
    printf("%-8d %-50s %-13d %-100s %-30s %-5d %-10d %-12s\n",
           record.id,
           record.name,
           record.dept_id,
           record.address,
           record.post,
           record.age,
           record.salary,
           record.phone);
}


// View All Employees

void viewEmployees()
{
    if (employeeCount == 0)
    {
        printf("No employee records found!\n");
        return;
    }

    printEmployeeHeader();

    for (int i = 0; i < employeeCount; i++)
    {
        printEmployee(employees[i]);
    }

    printf("Total Employees: %d\n", employeeCount);
}


// Search Employee

void searchEmployee()
{
    int id, index;

    printf("Enter Employee ID to search: ");
    id = readNumber();

    index = findEmployeeIndex(id);

    if (index == -1)
    {
        printf("Employee not found!\n");
        return;
    }

    printEmployeeHeader();

    printEmployee(employees[index]);
}


// Change Employee Department

void changeEmployeeDepartment(int index)
{
    int id;

    printf("Enter New Department ID: ");
    id = readNumber();

    if (!departmentExists(id))
    {
        printf("Department ID does not exist!\n");
        return;
    }

    departmentReferences[
        findDepartmentIndex(employees[index].dept_id)
    ]--;

    employees[index].dept_id = id;

    departmentReferences[
        findDepartmentIndex(id)
    ]++;

    printf("Department updated successfully!\n");
}


// Update Employee

void updateEmployee()
{
    int id, index, choice;

    printf("Enter Employee ID to update: ");
    id = readNumber();

    index = findEmployeeIndex(id);

    if (index == -1)
    {
        printf("Employee not found!\n");
        return;
    }

    do
    {
        printf("\n===== UPDATE EMPLOYEE =====\n");

        printf("1. Update Name\n");
        printf("2. Update Department ID\n");
        printf("3. Update Address\n");
        printf("4. Update Post\n");
        printf("5. Update Age\n");
        printf("6. Update Salary\n");
        printf("7. Update Phone\n");
        printf("0. Done\n");

        printf("Enter your choice: ");
        choice = readNumber();

        switch (choice)
        {
            case 1:

                printf("Enter New Name: ");

                readLine(employees[index].name,
                         sizeof(employees[index].name));

                printf("Name updated successfully!\n");
                break;


            case 2:

                changeEmployeeDepartment(index);
                break;


            case 3:

                printf("Enter New Address: ");

                readLine(employees[index].address,
                         sizeof(employees[index].address));

                printf("Address updated successfully!\n");
                break;


            case 4:

                printf("Enter New Post: ");

                readLine(employees[index].post,
                         sizeof(employees[index].post));

                printf("Post updated successfully!\n");
                break;


            case 5:

                printf("Enter New Age: ");

                employees[index].age = readNumber();

                printf("Age updated successfully!\n");
                break;


            case 6:

                printf("Enter New Salary: ");

                employees[index].salary = readNumber();

                printf("Salary updated successfully!\n");
                break;


            case 7:

                printf("Enter New Phone Number: ");

                readLine(employees[index].phone,
                         sizeof(employees[index].phone));

                printf("Phone updated successfully!\n");
                break;


            case 0:

                break;


            default:

                printf("Invalid choice!\n");
        }

    } while (choice != 0);
}


// Delete Employee

void deleteEmployee()
{
    int id, index;

    printf("Enter Employee ID to delete: ");
    id = readNumber();

    index = findEmployeeIndex(id);

    if (index == -1)
    {
        printf("Employee not found!\n");
        return;
    }

    if (employeeReferences[index] > 0)
    {
        printf("Cannot delete: Employee is linked to existing courses!\n");
        return;
    }

    departmentReferences[
        findDepartmentIndex(employees[index].dept_id)
    ]--;

    for (int i = index; i < employeeCount - 1; i++)
    {
        employees[i] = employees[i + 1];

        employeeReferences[i] =
            employeeReferences[i + 1];
    }

    employeeCount--;

    printf("Employee deleted successfully!\n");
}


// Employee Service Menu

void employeeMenu()
{
    int choice;

    do
    {
        printf("\n===== EMPLOYEE MANAGEMENT =====\n");

        printf("1. Add Employee\n");
        printf("2. View All Employees\n");
        printf("3. Search Employee\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("0. Back to Main Menu\n");

        printf("Enter your choice: ");
        choice = readNumber();

        switch (choice)
        {
            case 1:

                addEmployee();
                break;


            case 2:

                viewEmployees();
                break;


            case 3:

                searchEmployee();
                break;


            case 4:

                updateEmployee();
                break;


            case 5:

                deleteEmployee();
                break;


            case 0:

                break;


            default:

                printf("Invalid choice!\n");
        }

    } while (choice != 0);
}
