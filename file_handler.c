#include<stdio.h>
#include<stdlib.h>
#include"file_handler.h"

int saveStudentRecords(const struct Student *records, int count)
{
	FILE *fp;

	fp = fopen("students.dat", "wb");

	if(fp == NULL)
	{
		perror("File opening failed");
		return 0;
	}

	if(fwrite(&count, sizeof(int), 1, fp) != 1)
	{
		fclose(fp);
		return 0;
	}

	if(count > 0 && fwrite(records, sizeof(struct Student), count, fp) != (size_t)count)
	{
		fclose(fp);
		return 0;
	}

	fclose(fp);

	printf("\nStudent records saved successfully!\n");

	return 1;
}

int loadStudentRecords(struct Student **records, int *count)
{
	FILE *fp;
	int total;
	struct Student *temp;

	fp = fopen("students.dat", "rb");

	if(fp == NULL)
	{
		perror("File opening failed");
		return 0;
	}

	if(fread(&total, sizeof(int), 1, fp) != 1 || total < 0 || total > 100000)
	{
		printf("Invalid file format!\n");
		fclose(fp);
		return 0;
	}

	temp = NULL;

	if(total > 0)
	{
		temp = malloc(total * sizeof(struct Student));

		if(temp == NULL)
		{
			printf("Memory allocation failed!\n");
			fclose(fp);
			return 0;
		}

		if(fread(temp, sizeof(struct Student), total, fp) != (size_t)total)
		{
			printf("Error reading student records!\n");
			free(temp);
			fclose(fp);
			return 0;
		}
	}

	fclose(fp);

	*records = temp;
	*count = total;

	printf("\nStudent records loaded successfully!\n");

	return 1;
}

int saveStudentRecordsText(const struct Student *records, int count)
{
	FILE *fp = fopen("students.txt", "w");

	if (fp == NULL)
	{
		perror("File opening failed");
		return 0;
	}

	for (int i = 0; i < count; i++)
	{
		fprintf(fp, "%d|%s|%d|", records[i].id, records[i].name, records[i].age);

		for (int j = 0; j < 5; j++)
		{
			fprintf(fp, "%.2f|", records[i].marks[j]);
		}

		fprintf(fp, "\n");
	}

	fclose(fp);

	printf("Student records saved in text file successfully!\n");

	return 1;
}

int loadStudentRecordsText(struct Student **records, int *count)
{
	FILE *fp = fopen("students.txt", "r");
	char line[200];
	int capacity = 2;
	int total = 0;

	struct Student *temp = malloc(capacity * sizeof(struct Student));

	if (fp == NULL)
	{
		perror("File opening failed");
		free(temp);
		return 0;
	}

	if (temp == NULL)
	{
		printf("Memory allocation failed!\n");
		fclose(fp);
		return 0;
	}

	while (fgets(line, sizeof(line), fp) != NULL)
	{
		if (total == capacity)
		{
			capacity *= 2;

			struct Student *newTemp = realloc(temp, capacity * sizeof(struct Student));

			if (newTemp == NULL)
			{
				printf("Memory allocation failed!\n");
				free(temp);
				fclose(fp);
				return 0;
			}

			temp = newTemp;
		}

		struct Student s;

		if (sscanf(line, "%d|%49[^|]|%d|%f|%f|%f|%f|%f",&s.id, s.name, &s.age,&s.marks[0], &s.marks[1],	&s.marks[2], &s.marks[3], &s.marks[4]) != 8)
		{
			printf("Invalid record in text file!\n");
			free(temp);
			fclose(fp);
			return 0;
		}

		s.total = 0;

		for (int j = 0; j < 5; j++)
			s.total += s.marks[j];

		s.percentage = s.total / 5.0f;

		temp[total++] = s;
	}

	fclose(fp);

	*records = temp;
	*count = total;

	printf("Records loaded from text file successfully!\n");

	return 1;
}
