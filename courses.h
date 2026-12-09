#ifndef COURSES_H
#define COURSES_H

void courseMenu(void);
void addCourse(void);
void viewCourses(void);
void searchCourse(void);
void updateCourse(void);
void deleteCourse(void);

int findCourseIndex(int id);
int courseExists(int id);
extern int courseReferences[];

#endif