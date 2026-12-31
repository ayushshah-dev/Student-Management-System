#ifndef STUDENT_H
#define STUDENT_H

struct Student
{
    int id;
    char name[50];
    int age;
    float marks[5];
    float total;
    float percentage;
};

void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);
void cleanupStudents(void);
void sortStudents(void);
void findTopper(void);
void displayGrades(void);
void saveStudentsToFile(void);
void loadStudentsFromFile(void);
void saveStudentsToTextFile(void);
void loadStudentsFromTextFile(void);
int getValidInteger(const char *);
int isValidName(char *);
int getValidMarks(void);

#endif
