#ifndef EMPLOYEE_H
#define EMPLOYEE_H

void employeeMenu(void);
void addEmployee(void);
void viewEmployees(void);
void searchEmployee(void);
void updateEmployee(void);
void deleteEmployee(void);

int findEmployeeIndex(int id);
int employeeExists(int id);
int teacherExists(int id);

extern int employeeReferences[];

void loadEmployees(void);

#endif