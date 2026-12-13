
#College Management System

📌 Project Description

The College Management System is a C-based project developed to manage and organize college-related information efficiently using MySQL as the database.

It provides basic operations such as adding, displaying, searching, updating, and deleting records.

🎯 Project Objectives

- To manage student information.
- To maintain employee and teacher records.
- To manage course details.
- To perform CRUD operations.
- To store and retrieve data using MySQL.

🛠️ Technologies Used

- Programming Language: C
- Database: MySQL
- IDE: Visual Studio Code
- Version Control: Git and GitHub

📚 Modules

1. Student Module

- Add Student
- Display Student
- Search Student
- Update Student
- Delete Student

2. Employee Module

- Add Employee
- Display Employee
- Search Employee
- Update Employee
- Delete Employee

3. Courses Module

- Add Course
- Display Course
- Search Course
- Update Course
- Delete Course

🗄️ Database

MySQL is used to store and manage college-related information.

The database name is "college" and it contains three tables:

- "student"
- "employee"
- "course"

The database and tables are created using SQL commands provided in the "college.sql" file.

⚙️ Features

- Menu-driven program.
- Modular programming using separate C files and header files.
- CRUD operations.
- MySQL database connectivity.
- Organized management of college records.

▶️ How to Run the Project

Follow these steps to execute the College Management System:

Step 1: Clone the Repository

Clone the GitHub repository and open the project folder in Visual Studio Code.

Step 2: Start MySQL Server

Make sure the MySQL Server is installed and running on your system.

Open MySQL Command Line Client and execute the SQL commands from "college.sql" to create the "college" database and its tables.

To verify the database, execute:

USE college;
SHOW TABLES;

Step 3: MySQL Connection in main.c

The MySQL database connection is handled in "main.c".

- A global "MYSQL *conn" variable is declared to maintain the database connection.
- The "connectDB()" function initializes the MySQL connection and connects the C program to the "college" database using MySQL C API functions.
- The connection is established before calling the respective modules.
- The "employee.c", "courses.c", and "student.c" modules use this database connection to execute SQL queries and perform database operations.

Step 4: Compile the C Program

Open the VS Code terminal in the project directory.

Compile all the C source files together using GCC along with the required MySQL Connector/C include and library paths.

Example:

gcc main.c employee.c courses.c student.c -o college.exe

The MySQL Connector/C configuration must also be included in the compilation command according to the installed connector paths.

Step 5: Execute the Program

After successful compilation, execute the program in the VS Code terminal:

.\college.exe

The main menu will appear, allowing the user to select Student, Employee, or Courses modules.

Step 6: Verify Records in MySQL

After inserting or updating records through the program, open MySQL Command Line Client and execute:

USE college;

SELECT * FROM student;
SELECT * FROM employee;
SELECT * FROM course;

The stored records can be viewed directly in MySQL, confirming that the C program is connected to the database successfully.

👩‍💻 Contributors

- Each team member contributed to different modules of the project.
- 
1. Ayushi Bhalerao – Main Program and Database
   
   - Modules: "main.c", "college.sql"
   - GitHub: "Ayushi Bhalerao" (https://github.com/Ayushi-2727)

2. Divya Thakur – Courses Module
   
   - Files: "courses.c", "courses.h"
   - GitHub: "Divya Thakur" (https://github.com/divyathakur8765-jpg)

3. Sanskriti Gupta – Student Module
   
   - Files: "student.c", "student.h"
   - GitHub: "Sanskriti Gupta" (https://github.com/qauntamkriti)

4. Nancy Chaurasiya – Student Module
   
   - Files: "student.c", "student.h"
   - GitHub: "Nancy Chaurasiya" (https://github.com/NaincyChaurasiya)

5. Mansi Bhoir – Employee Module
   
   - Files: "employee.c", "employee.h"
   - GitHub: "Mansi Bhoir" (https://github.com/mansinb32-coder)

6. Chinmai Pachupate – Employee Module
   
   - Files: "employee.c", "employee.h"
   - GitHub: "Chinmai Pachupate" (https://github.com/chinmaipachupate13-oss)

📌 Conclusion

The College Management System simplifies the management of student, employee, and course information through a structured C program integrated with a MySQL database. It demonstrates modular programming, database connectivity, and CRUD operations.
