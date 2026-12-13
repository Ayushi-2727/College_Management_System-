#ifndef STUDENT_H
#define STUDENT_H
#define MAX 100
struct Student
{
    int id;
    char name[41];
    char phone[17];
    int year;
    int courseId;
};
extern struct Student s[MAX];
extern int count;
void studentClearInput();
void studentReadLine(char str[], int size);
int studentReadInteger(const char *message);
int findStudent(int id);
int readStudentID(void);
void readStudentName(char name[], int size);
int readStudentYear(void);
int readStudentCourseID(void);
void insertStudent(void);
void displayStudentHeader(void);
void displayStudent(struct Student record);
void viewStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);
void studentMenu(void);
#endif