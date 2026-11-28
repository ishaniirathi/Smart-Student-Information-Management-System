/*
 * Smart Student Information Management System
 * PPS Project - C Programming
 *
 * Concepts used:
 * structures, array of structures, functions, pointers,
 * dynamic memory allocation (malloc/free), loops and conditions.
 *
 * Grade scale used in this sample (confirm with your teacher):
 * A: 90-100, B: 80-89, C: 70-79, D: 60-69,
 * E: 50-59, F: below 50.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define SUBJECTS 5
#define NAME_LENGTH 50

typedef struct {
    int rollNo;
    char name[NAME_LENGTH];
    int marks[SUBJECTS];
    int total;
    float average;
    char grade;
} Student;

/* Read a valid integer from the user. */
int readInteger(const char *prompt, int min, int max) {
    char line[100];
    char *end;
    long value;

    while (1) {
        printf("%s", prompt);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nInput ended. Exiting.\n");
            exit(EXIT_FAILURE);
        }

        errno = 0;
        value = strtol(line, &end, 10);

        while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') {
            end++;
        }

        if (end == line || *end != '\0' || errno == ERANGE ||
            value < min || value > max) {
            printf("Please enter a whole number between %d and %d.\n", min, max);
        } else {
            return (int)value;
        }
    }
}

/* Read a non-empty student name. */
void readName(char name[], int size) {
    while (1) {
        printf("Enter student name: ");

        if (fgets(name, size, stdin) == NULL) {
            printf("\nInput ended. Exiting.\n");
            exit(EXIT_FAILURE);
        }

        name[strcspn(name, "\n")] = '\0';

        if (strlen(name) == 0) {
            printf("Name cannot be empty. Try again.\n");
        } else {
            return;
        }
    }
}

/* Input student details. */
void inputStudents(Student *students, int count) {
    int i, j;

    for (i = 0; i < count; i++) {
        printf("\n========== Student %d ==========\n", i + 1);

        students[i].rollNo = readInteger("Enter roll number: ", 1, 1000000);
        readName(students[i].name, NAME_LENGTH);

        for (j = 0; j < SUBJECTS; j++) {
            char prompt[80];
            snprintf(prompt, sizeof(prompt), "Enter marks for subject %d (0-100): ", j + 1);
            students[i].marks[j] = readInteger(prompt, 0, 100);
        }
    }
}

/* Calculate total, average and grade for every student. */
void calculateResults(Student *students, int count) {
    int i, j;

    for (i = 0; i < count; i++) {
        students[i].total = 0;

        for (j = 0; j < SUBJECTS; j++) {
            students[i].total += students[i].marks[j];
        }

        students[i].average = students[i].total / (float)SUBJECTS;

        if (students[i].average >= 90)
            students[i].grade = 'A';
        else if (students[i].average >= 80)
            students[i].grade = 'B';
        else if (students[i].average >= 70)
            students[i].grade = 'C';
        else if (students[i].average >= 60)
            students[i].grade = 'D';
        else if (students[i].average >= 50)
            students[i].grade = 'E';
        else
            students[i].grade = 'F';
    }
}

/* Display all student records in a formatted table. */
void displayStudents(const Student *students, int count) {
    int i;

    printf("\n================ STUDENT RECORDS ================\n");
    printf("%-8s %-20s %-8s %-10s %-7s\n",
           "Roll No", "Name", "Total", "Average", "Grade");
    printf("-------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-8d %-20.20s %-8d %-10.2f %-7c\n",
               students[i].rollNo,
               students[i].name,
               students[i].total,
               students[i].average,
               students[i].grade);
    }
}

/* Display all students tied for the highest total. */
void displayTopperList(const Student *students, int count) {
    int i, highest = students[0].total;

    for (i = 1; i < count; i++) {
        if (students[i].total > highest) {
            highest = students[i].total;
        }
    }

    printf("\n================ TOPPER LIST ================\n");
    printf("Highest total: %d / %d\n", highest, SUBJECTS * 100);
    for (i = 0; i < count; i++) {
        if (students[i].total == highest) {
            printf("Roll No: %d | Name: %s | Average: %.2f%%\n",
                   students[i].rollNo, students[i].name, students[i].average);
        }
    }
}

/* Display class-level statistics. */
void classSummary(const Student *students, int count) {
    int i, highest = students[0].total, lowest = students[0].total;
    long grandTotal = 0;
    float classAverage;

    for (i = 0; i < count; i++) {
        grandTotal += students[i].total;

        if (students[i].total > highest)
            highest = students[i].total;

        if (students[i].total < lowest)
            lowest = students[i].total;
    }

    classAverage = grandTotal / (float)(count * SUBJECTS);

    printf("\n================ CLASS SUMMARY ================\n");
    printf("Number of students : %d\n", count);
    printf("Class average      : %.2f%%\n", classAverage);
    printf("Highest total      : %d / %d\n", highest, SUBJECTS * 100);
    printf("Lowest total       : %d / %d\n", lowest, SUBJECTS * 100);
    printf("Topper(s):\n");

    for (i = 0; i < count; i++) {
        if (students[i].total == highest) {
            printf("  %s (Roll No: %d)\n", students[i].name, students[i].rollNo);
        }
    }
}

int main(void) {
    Student *students;
    int count, choice;

    printf("===============================================\n");
    printf("     SMART STUDENT INFORMATION MANAGEMENT\n");
    printf("===============================================\n");

    count = readInteger("Enter number of students: ", 1, 500);

    /* Dynamic memory allocation for an array of structures. */
    students = (Student *)malloc(count * sizeof(Student));

    if (students == NULL) {
        printf("Memory allocation failed. Program cannot continue.\n");
        return EXIT_FAILURE;
    }

    inputStudents(students, count);
    calculateResults(students, count);

    do {
        printf("\n=============== MAIN MENU ===============\n");
        printf("1. Display all student records\n");
        printf("2. Display topper list\n");
        printf("3. Display class summary\n");
        printf("4. Display all reports\n");
        printf("5. Exit\n");

        choice = readInteger("Enter your choice: ", 1, 5);

        switch (choice) {
            case 1:
                displayStudents(students, count);
                break;
            case 2:
                displayTopperList(students, count);
                break;
            case 3:
                classSummary(students, count);
                break;
            case 4:
                displayStudents(students, count);
                displayTopperList(students, count);
                classSummary(students, count);
                break;
            case 5:
                printf("Thank you for using the Student Management System.\n");
                break;
        }
    } while (choice != 5);

    /* Release dynamically allocated memory. */
    free(students);
    students = NULL;

    return 0;
}
