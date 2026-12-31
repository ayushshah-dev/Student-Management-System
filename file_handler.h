#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include"student.h"

int saveStudentRecords(const struct Student *records, int count);
int loadStudentRecords(struct Student **records, int *count);
int saveStudentRecordsText(const struct Student *records, int count);
int loadStudentRecordsText(struct Student **records, int *count);

#endif
