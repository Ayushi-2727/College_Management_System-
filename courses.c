#include<stdio.h>


struct course {
    int course_id;
    char name[50];
    char duration[20];
    float fees;
    int teacher_id;
};
int n;
struct course c[100];
void clearInput( )  {
    int c = getchar( );
    while(c != '\n' && c != EOF)
    c = getchar( );
}

void readline(char str[], int size)  {
    if(fgets(str, size, stdin) == NULL)  {
        str[0] = '\0';
        return;
    }
    int i = 0;
    while(str[i] != '\0' && str[i] != '\n')
       i++;
    if(str[i] == '\n')  {
        str[i] = '\0';
    }
    else  {
        clearInput( );
    }
}

void data( )  {
    printf("Enter course ID: ");
    scanf("%d", &c[n].course_id);
    clearInput( );
    printf("Enter course name: \n");
    readline(c[n].name,50);
    printf("Enter duration of the course: ");
    readline(c[n].duration, 20);
    printf("Enter course fees: ");
    scanf("%f", &c[n].fees);
    clearInput( );
    printf("Enter teacher ID: ");
    scanf("%d", &c[n].teacher_id);
    clearInput( );
    n++;
}

void displayHeader( )  {
    printf("\n");
    printf("----------------------------------------------------------------\n");
    printf("%-10s %-20s %-10s %-10s %-10s\n", "Course ID", "Course Name", "Duration", "Fees", "Teacher ID");
    printf("----------------------------------------------------------------\n");
}
void displayRow(int i)  {
    printf("%-10d %-20s %-10s %-10.2f %-10d\n", c[i].course_id, c[i].name, c[i].duration, c[i].fees, c[i].teacher_id);
}

void viewData( )  {
    int i;
    if(n == 0)  {
        printf("\nNo Courses Available!");
        return;
    }
    displayHeader( );
    for(i=0; i<n; i++)  {
        displayRow(i);
    }
    printf("---------------------------------------------------------------\n");
    }


void searchCourse( )  {
    int id;
    int found = 0;
    printf("\nEnter Course ID");
    scanf("%d", &id);
    clearInput( );
    for(int i=0; i<n; i++)  {
    if(c[i].course_id == id)  {
        printf("\nCourse Details %d\n", i + 1);
        printf("Course ID: %d\n", c[i].course_id);
        printf("Course name: %s\n", c[i].name);
        printf("Course Duration: %s\n", c[i].duration);
        printf("Course fees: %f\n", c[i].fees);
        printf("Teacher ID: %d\n",c[i].teacher_id);
        found = 1;
        break;
    }
}
if(found == 0)  {
    printf("\nCourse not found\n");
}
}

void delete( )    {
    int id, found = 0;
    printf("Enter Course ID: ");
    scanf("%d", &id);
    clearInput( );
    for(int i=0; i<n; i++)  {
        if(c[i].course_id == id)  {
            for(int j=i; j < n -1; j++) {
                c[j] = c[j + 1];
            }
            n--;
            found = 1;
            printf("\nCourse Details deleted successfully");
            break;
        }
    }
    if(found == 0)   {
        printf("\nCourse not found");
    }
}
void update( )  {
    int id, i, found = 0;
    char ch;
    printf("Enter Course ID: ");
    scanf("%d", &id);
    clearInput( );

    for(i=0; i<n; i++)  {
        if(c[i].course_id == id)  {
            found = 1;
            

                printf("\n1. Update course ID(y/n): ");
                scanf(" %c", &ch);
                if(ch == 'y')  {
                    printf("Enter new course ID: ");
                    scanf("%d", &c[i].course_id);
                }
                clearInput( );

                printf("\n2.Update course name(y/n): ");
                scanf(" %c", &ch);
                clearInput( );
                if(ch == 'y')  {
                    printf("Enter new course name: ");
                    readline(c[i].name, 50);
                }

                printf("\n3.Update duration(y/n): ");
                scanf(" %c", &ch);
                clearInput( );
                if(ch == 'y')  {
                    printf("Enter new duration for the course: ");
                    readline(c[i].duration, 20);
                }

                printf("\n4.Update fees(y/n): ");
                scanf("%c", &ch);
                clearInput( );
                if(ch == 'y')  {
                    printf("Enter new fees: ");
                    scanf("%f", &c[i].fees);
                    clearInput( );
                }

                printf("\n5.Update teacher ID(y/n): ");
                scanf(" %c", &ch);
                clearInput( );
                if(ch == 'y')   {
                    printf("Enter new teacher ID: ");
                    scanf("%d", &c[i].teacher_id);
                    clearInput( );
                }
                printf("\nCourse Updated Successfully.");
                return;
                }     
        }
        if(found == 0)  
        printf("Course not found!\n");
        }  
    

int main( )   {
    int choice;


    do {
        printf("\n======COURSE MANAGEMENT======\n");
        printf("\n1.Add course details");
        printf("\n2.Display course deatils");
        printf("\n3.Search course details");
        printf("\n4.Update course details");
        printf("\n5.Delete course deatils");
        printf("\n6.Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch(choice)  
        {
            case 1: data( );
            break;

            case 2: viewData( );
            break;

            case 3: searchCourse( );
            break;

            case 4: update( );
            break;

            case 5: delete( );
            break;

            case 6: printf("\nExiting.....");
            break;

            default : printf("Invalid Choice!");
        }
    }   while(choice != 6);
    return 0;
}
