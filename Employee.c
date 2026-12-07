#include <stdio.h>
#include <stdlib.h>
#include <string.h>
MYSQL *conn;

void clearInput()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void readLine(char str[], int size)
{
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

#include "employee.c"

int main()
{
    printf("Program Started!\n");
    fflush(stdout);
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        return 1;
    }

    if (mysql_real_connect(conn, "localhost", "root", "mysqlmansi2026",
                           "college", 3306, NULL, 0) == NULL)
    {
        printf("Connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }

    printf("Database Connected Successfully!\n");

    loadEmployees();

    employeeMenu();

    mysql_close(conn);

    return 0;
}
