#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include"student.h"
#include"file_handler.h"

struct Student *students = NULL;

int studentCount = 0;
int capacity = 0;

int getValidInteger(const char *message)
{
	int value;

	while (1)
	{
		printf("%s", message);

		if (scanf("%d", &value) == 1)
			return value;

		printf("Invalid input! Enter a valid integer.\n");

		while (getchar() != '\n');
	}
}

int isValidName(char name[])
{
	int i;

	if (name[0] == '\0')
		return 0;

	for (i = 0; name[i] != '\0'; i++)
	{
		if (!isalpha((unsigned char)name[i]) && name[i] != ' ')
			return 0;
	}

	return 1;
}

int getValidMarks(void)
{
	float marks;

	while (1)
	{
		if (scanf("%f", &marks) != 1)
		{
			printf("Invalid input! Enter numeric marks: ");

			while (getchar() != '\n');
			continue;
		}

		if (marks < 0 || marks > 100)
		{
			printf("Marks must be between 0 and 100: ");
			continue;
		}

		return marks;
	}
}

void addStudent()
{
	int i,j;

	if(studentCount == capacity)
	{
		int newCapacity = (capacity == 0) ? 2 : capacity * 2;

		struct Student *temp;

		temp = realloc(students,
				newCapacity * sizeof(struct Student));

		if(temp == NULL)
		{
			printf("Memory allocation failed!\n");
			return;
		}

		students = temp;
		capacity = newCapacity;
	}

	do
	{
		students[studentCount].id =
			getValidInteger("Enter Student ID: ");

		if (students[studentCount].id <= 0)
		{
			printf("ID must be positive!\n");
			continue;
		}

		for (j = 0; j < studentCount; j++)
		{
			if (students[j].id == students[studentCount].id)
			{
				printf("Student ID already exists! Enter another ID.\n");
				break;
			}
		}

	} while (students[studentCount].id <= 0 || j < studentCount);

	do
	{
		printf("Enter Student Name: ");

		fgets(students[studentCount].name,
				sizeof(students[studentCount].name), stdin);

		students[studentCount].name[
			strcspn(students[studentCount].name, "\n")] = '\0';

		if (!isValidName(students[studentCount].name))
			printf("Invalid name! Use alphabets and spaces only.\n");

	} while (!isValidName(students[studentCount].name));

	do
	{
		students[studentCount].age =
			getValidInteger("Enter Student Age: ");

		if (students[studentCount].age < 1 ||
				students[studentCount].age > 100)
			printf("Invalid age! Enter age between 1 and 100.\n");

	} while (students[studentCount].age < 1 ||
			students[studentCount].age > 100);

	students[studentCount].total = 0;

	for(i = 0; i < 5; i++)
	{
		printf("Enter marks for Subject %d: ", i + 1);
		students[studentCount].marks[i] = getValidMarks();

		students[studentCount].total +=
			students[studentCount].marks[i];
	}

	students[studentCount].percentage =
		students[studentCount].total / 5;

	studentCount++;

	printf("\nStudent added successfully!\n");
}

void displayStudents()
{
	int i;

	if(studentCount == 0)
	{
		printf("\nNo student records available.\n");
		return;
	}

	for(i = 0; i < studentCount; i++)
	{
		printf("\n-------------------------\n");
		printf("Student ID: %d\n", students[i].id);
		printf("\n-------------------------\n");
		printf("Student ID: %d\n", students[i].id);
		printf("Name: %s\n", students[i].name);
		printf("Age: %d\n", students[i].age);
		printf("Total Marks: %.2f\n", students[i].total);
		printf("Percentage: %.2f%%\n", students[i].percentage);
	}
}
void searchStudent()
{
	int searchID;
	int i;
	int found = 0;

	printf("\nEnter Student ID to search: ");
	scanf("%d", &searchID);

	for(i = 0; i < studentCount; i++)
	{
		if(students[i].id == searchID)
		{
			printf("\nStudent Found!\n");
			printf("-------------------------\n");

			printf("Student ID: %d\n", students[i].id);
			printf("Name: %s\n", students[i].name);
			printf("Age: %d\n", students[i].age);
			printf("Total Marks: %.2f\n", students[i].total);
			printf("Percentage: %.2f%%\n", students[i].percentage);

			found = 1;
			break;
		}
	}

	if(found == 0)
	{
		printf("\nStudent record not found!\n");
	}
}

void updateStudent()
{
	int searchID;
	int i, j;
	int found = 0;

	printf("\nEnter Student ID to update: ");
	scanf("%d", &searchID);

	for(i = 0; i < studentCount; i++)
	{
		if(students[i].id == searchID)
		{
			found = 1;

			printf("\nStudent Found!\n");

			printf("Enter New Name: ");
			scanf(" %[^\n]", students[i].name);

			printf("Enter New Age: ");
			scanf("%d", &students[i].age);

			students[i].total = 0;

			for(j = 0; j < 5; j++)
			{
				printf("Enter New Marks for Subject %d: ", j + 1);
				scanf("%f", &students[i].marks[j]);

				students[i].total += students[i].marks[j];
			}

			students[i].percentage = students[i].total / 5;

			printf("\nStudent details updated successfully!\n");
			break;
		}
	}

	if(found == 0)
	{
		printf("\nStudent record not found!\n");
	}
}

void deleteStudent()
{
	int searchID;
	int i, j;
	int found = 0;

	printf("\nEnter Student ID to delete: ");
	scanf("%d", &searchID);

	for(i = 0; i < studentCount; i++)
	{
		if(students[i].id == searchID)
		{
			found = 1;
			break;
		}
	}

	if(found == 1)
	{
		for(j = i; j < studentCount - 1; j++)
		{
			students[j] = students[j + 1];
		}

		studentCount--;

		printf("\nStudent record deleted successfully!\n");
	}
	else
	{
		printf("\nStudent record not found!\n");
	}
}

void sortStudents()
{
	int i, j;
	struct Student temp;

	if(studentCount == 0)
	{
		printf("\nNo student records available!\n");
		return;
	}

	for(i = 0; i < studentCount - 1; i++)
	{
		for(j = 0; j < studentCount - i - 1; j++)
		{
			if(students[j].percentage < students[j + 1].percentage)
			{
				temp = students[j];
				students[j] = students[j + 1];
				students[j + 1] = temp;
			}
		}
	}

	printf("\nStudents sorted by percentage (Highest to Lowest)!\n");

	displayStudents();
}

void findTopper()
{
	int i;
	int topperIndex = 0;

	if(studentCount == 0)
	{
		printf("\nNo student records available!\n");
		return;
	}

	for(i = 1; i < studentCount; i++)
	{
		if(students[i].percentage >
				students[topperIndex].percentage)
		{
			topperIndex = i;
		}
	}

	printf("\n===== TOPPER DETAILS =====\n");
	printf("Student ID: %d\n", students[topperIndex].id);
	printf("Name: %s\n", students[topperIndex].name);
	printf("Percentage: %.2f%%\n",
			students[topperIndex].percentage);
}

void displayGrades()
{
	int i;
	char grade;

	if(studentCount == 0)
	{
		printf("\nNo student records available!\n");
		return;
	}

	printf("\n===== STUDENT GRADES =====\n");

	for(i = 0; i < studentCount; i++)
	{
		if(students[i].percentage >= 90)
			grade = 'A';
		else if(students[i].percentage >= 80)
			grade = 'B';
		else if(students[i].percentage >= 70)
			grade = 'C';
		else if(students[i].percentage >= 60)
			grade = 'D';
		else if(students[i].percentage >= 40)
			grade = 'E';
		else
			grade = 'F';

		printf("\nID: %d", students[i].id);
		printf("\nName: %s", students[i].name);
		printf("\nPercentage: %.2f%%",
				students[i].percentage);
		printf("\nGrade: %c\n", grade);
	}
}

void cleanupStudents()
{
	free(students);

	students = NULL;
	studentCount = 0;
	capacity = 0;

	printf("Memory released successfully!\n");
}

void saveStudentsToFile()
{
	saveStudentRecords(students, studentCount);
}

void loadStudentsFromFile()
{
	struct Student *temp;
	int count;

	if(loadStudentRecords(&temp, &count))
	{
		free(students);

		students = temp;
		studentCount = count;
		capacity = count;
	}
}

void saveStudentsToTextFile(void)
{
	saveStudentRecordsText(students, studentCount);
}

void loadStudentsFromTextFile(void)
{
	struct Student *temp;
	int count;

	if (loadStudentRecordsText(&temp, &count))
	{
		free(students);
		students = temp;
		studentCount = count;
		capacity = count;
	}
}
