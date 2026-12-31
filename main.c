#include <stdio.h>
#include "student.h"

int main()
{
    int choice;

    do
    {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
printf("2. Display Students\n");
printf("3. Search Student\n");
printf("4. Update Student\n");
printf("5. Delete Student\n");
printf("6. Sort Students by Percentage\n");
printf("7. Find Topper\n");
printf("8. Display Grades\n");
printf("9. Save Student Records\n");
printf("10. Load Student Records\n");
printf("11. Save Student Records as Text\n");
printf("12. Load Student Records from Text\n");
	printf("13. Exit\n");
	printf("\nEnter your choice: ");
	do
{
    choice = getValidInteger("Enter choice: ");

    if (choice < 1 || choice > 13)
        printf("Invalid choice! Enter between 1 and 13.\n");

} while (choice < 1 || choice > 13);

	switch(choice)
	{
		case 1:
			addStudent();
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
case 6:
    sortStudents();
    break;
case 7:
    findTopper();
    break;
case 8:
    displayGrades();
    break;
    case 9:
    saveStudentsToFile();
    break;

case 10:
    loadStudentsFromFile();
    break;
case 11:
    saveStudentsToTextFile();
    break;

case 12:
    loadStudentsFromTextFile();
    break;

case 13:
    printf("Exiting program...\n");
    break;
		default:
			printf("Invalid choice!\n");
	}

    } while(choice != 13);
cleanupStudents();
    return 0;
}
