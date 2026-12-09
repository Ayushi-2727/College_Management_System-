#ifndef STUDENT_H
#define STUDENT_H

#define MAX 100

// Student Structure
struct Student
{
    int id;
    char name[41];
    char phone[17];
    int year;
    int courseId;
};

// External Student Array
extern struct Student s[MAX];

// External Student Count
extern int count;

// Input Handling Functions
void studentClearInput();

void studentReadLine(char str[], int size);

int studentReadInteger(const char *message);

// Student Search Function
int findStudent(int id);

// Student Validation Functions
int readStudentID();

void readStudentName(char name[], int size);

int readStudentYear();

int readStudentCourseID();

// Student Management Functions
void insertStudent();

void displayStudentHeader();

void displayStudent(struct Student record);

void viewStudents();

void searchStudent();

void updateStudent();

void deleteStudent();

// Student Menu
void studentMenu();

#endif