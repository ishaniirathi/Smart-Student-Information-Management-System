SMART STUDENT INFORMATION MANAGEMENT SYSTEM
PPS Project - C Programming

FILES
- smart_student_management.c : complete C source code
- Project_Report.docx        : editable project report

HOW TO RUN
1. Open the .c file in Code::Blocks, VS Code with a C compiler, or an online C compiler such as OnlineGDB.
2. Select C language / C compiler.
3. Compile and run the program.
4. Enter the number of students, then each student's roll number, name and five subject marks.
5. Use the menu to display records, topper list and class summary.

FEATURES
- Stores multiple students using an array of structures.
- Uses malloc() for dynamic memory allocation and free() to release memory.
- Uses separate functions for input, calculation, display, topper list and class summary.
- Calculates total, average and grade.
- Validates marks from 0 to 100.
- Shows all students tied for the highest total.

IMPORTANT
The sample grade scale is A: 90-100, B: 80-89, C: 70-79, D: 60-69,
E: 50-59, F: below 50. Confirm this scale with your teacher and change
the conditions in calculateResults() if your teacher specifies another scale.

This program takes student data during one run; it does not save records permanently
to a file after the program closes. Permanent file storage was not listed in the
provided project description.
