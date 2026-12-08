#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX 100


// STRUCTURE DECLARATION //

struct Student
{
    int id;
    char name[41];
    char phone[17];
    int year;
    int courseId;
};

// Global student database
struct Student s[MAX];
int count = 0;

// INPUT HANDLING FUNCTIONS //

// Clear leftover input characters
void clearInput()
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);
}


// Read string using fgets and remove newline
void readLine(char str[], int size)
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

    if (str[i] == '\n')
    {
        str[i] = '\0';
    }
    else
    {
        clearInput();
    }
}


// Read integer using scanf
int readInteger(const char *message)
{
    int value;
    int status;

    while (1)
    {
        printf("%s", message);

        status = scanf("%d", &value);

        if (status == 1)
        {
            clearInput();
            return value;
        }

        if (status == EOF)
        {
            printf("\nInput ended. Exiting...\n");
            exit(0);
        }

        printf("Invalid input! Enter a number.\n");
        clearInput();
    }
}


// Validate Student ID
int readStudentID()
{
    int id;

    do
    {
        id = readInteger("Enter Student ID: ");

        if (id <= 0)
        {
            printf("Wrong ID! ID must be greater than zero.\n");
        }

    } while (id <= 0);

    return id;
}


// Validate Academic Year
int readYear()
{
    int year;

    do
    {
        year = readInteger("Enter Academic Year (1-4): ");

        if (year < 1 || year > 4)
        {
            printf("Wrong year! Enter year between 1 and 4.\n");
        }

    } while (year < 1 || year > 4);

    return year;
}


// Validate Course ID
int readCourseID()
{
    int courseId;

    do
    {
        courseId = readInteger("Enter Course ID: ");

        if (courseId <= 0)
        {
            printf("Wrong Course ID! Enter a valid positive ID.\n");
        }

    } while (courseId <= 0);

    return courseId;
}


// Read non-empty student name
void readName(char name[], int size)
{
    do
    {
        printf("Enter Student Name: ");
        readLine(name, size);

        if (strlen(name) == 0)
        {
            printf("Name cannot be empty!\n");
        }

    } while (strlen(name) == 0);
}

// FIND STUDENT BY ID //

int findStudent(int id)

{
    int i;

    for (i = 0; i < count; i++)
    {
        if (s[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

// INPUT STUDENT DETAILS //

void inputDetails(int pos)
{
    readName(s[pos].name, sizeof(s[pos].name));

    printf("Enter Phone Number: ");
    readLine(s[pos].phone, sizeof(s[pos].phone));

    s[pos].year = readYear();

    s[pos].courseId = readCourseID();
}

// INSERT STUDENT //

void insertStudent()
{
    int id;

    if (count >= MAX)
    {
        printf("\nStudent database is full!\n");
        return;
    }

    id = readStudentID();

    if (findStudent(id) != -1)
    {
        printf("Student ID already exists!\n");
        return;
    } 

    s[count].id = id;

    inputDetails(count);

    count++;

    printf("\nStudent inserted successfully!\n");
}
// TABLE HEADING //
void tableHeading()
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


// ======================================
// DISPLAY ONE STUDENT
// ======================================

void displayOne(int i)
{
    printf("%-20s %-10d %-16s %-10d %-12d\n",
           s[i].name,
           s[i].id,
           s[i].phone,
           s[i].year,
           s[i].courseId);
    }

// DISPLAY ALL STUDENTS //

void displayStudents()
{
    int i;

    if (count == 0)
    {
        printf("\nNo student records available!\n");
        return;
    }

    tableHeading();

    for (i = 0; i < count; i++)
    {
        displayOne(i);
    }

    printf("--------------------------------------------------------------------\n");
}

// SEARCH STUDENT //

void searchStudent()
{
    int id, pos;

    id = readStudentID();

    pos = findStudent(id);

    if (pos == -1)
    {
        printf("\nStudent not found!\n");
    }
    else
    {
        printf("\nStudent Found!\n");

        tableHeading();
        displayOne(pos);

        printf("--------------------------------------------------------------------\n");
    }
}
// UPDATE STUDENT //

 void updateStudent()
{
    int id, pos, i;
    char answer;
    int updated = 0;

    id = readStudentID();

    pos = findStudent(id);

    if (pos == -1)
    {
        printf("\nStudent not found!\n");
        return;
    }

    printf("\n========== UPDATE STUDENT ==========\n");

    for (i = 0; i < 4; i++)
    {
        while (1)
        {
            switch (i)
            {
                case 0:
                    printf("\nDo you want to update Name? (Y/N): ");
                    break;

                case 1:
                    printf("\nDo you want to update Phone Number? (Y/N): ");
                    break;

                case 2:
                    printf("\nDo you want to update Academic Year? (Y/N): ");
                    break;

                case 3:
               printf("\nDo you want to update Course ID? (Y/N): ");
                    break;
            }

            scanf(" %c", &answer);
            clearInput();

            if (answer == 'Y' || answer == 'y' ||
                answer == 'N' || answer == 'n')
            {
                break;
            }

            printf("Invalid input! Please enter Y or N.\n");
        }

        if (answer == 'Y' || answer == 'y')
        {
            switch (i)
            {
                case 0:
                    readName(s[pos].name, sizeof(s[pos].name));
                    updated = 1;
                    break;
                case 1:
                    printf("Enter New Phone Number: ");
                    readLine(s[pos].phone, sizeof(s[pos].phone));
                    updated = 1;
                    break;
                case 2:
                    s[pos].year = readYear();
                    updated = 1;
                    break;
                case 3:   s[pos].courseId = readCourseID();
                    updated = 1;
                    break;
            }
        }
    }
   

    if (updated)
    {
        printf("\nStudent details updated successfully!\n");

        tableHeading();
        displayOne(pos);

        printf("---------------------------------------------------------------\n");
    }
    else
    {
        printf("\nNo changes were made!\n");
    }
}
     
// DELETE STUDENT //
void deleteStudent()
{
    int id, pos, i;

    id = readStudentID();

    pos = findStudent(id);

    if (pos == -1)
    {
        printf("\nStudent not found!\n");
        return;
    }

    // Shift records to fill deleted position
    for (i = pos; i < count - 1; i++)
    {
        s[i] = s[i + 1];
    }

    count--;

    // Clear the last unused record
    memset(&s[count], 0, sizeof(s[count]));

    printf("\nStudent deleted successfully!\n");
}

// MAIN FUNCTION //

int main()
{
    int choice;

    do
    {
        printf("\n");
        printf("============================================\n");
        printf("          COLLEGE MANAGEMENT SYSTEM         \n");
        printf("============================================\n");
        printf("1. Insert Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("0. Exit\n");
        choice = readInteger("\nEnter your choice: ");
        switch (choice)
        {
            case 1:
                insertStudent();
                break;
            case 2:
                displayStudents();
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
            case 0:
                printf("\nExiting College Management System...\n");
                break;
            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);
    return 0;
}
