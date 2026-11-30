#include <stdio.h>
#include <string.h>

#define maxStudents 50

/* Struct: holds one student's record */
typedef struct {
    int id;
    char name[50];
    char major[40];
    double gpa;
} Student;

/* Function: find a student by ID, return index or -1 */
int findById(Student students[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Function: print one student's record */
void printStudent(Student s) {
    printf("  ID: %d | Name: %s | Major: %s | GPA: %.2f\n",
           s.id, s.name, s.major, s.gpa);
}

/* Function: add a new student to the array */
void addStudent(Student students[], int *count) {
    Student s;

    if (*count >= maxStudents) {
        printf("Record is full. Cannot add more students.\n");
        return;
    }

    printf("Enter student ID: ");
    scanf("%d", &s.id);

    if (findById(students, *count, s.id) != -1) {
        printf("A student with ID %d already exists.\n", s.id);
        return;
    }

    printf("Enter name: ");
    scanf(" %49[^\n]", s.name);
    printf("Enter major: ");
    scanf(" %39[^\n]", s.major);
    printf("Enter GPA: ");
    scanf("%lf", &s.gpa);

    if (s.gpa < 0.0 || s.gpa > 4.0) {
        printf("Invalid GPA. Must be between 0.0 and 4.0.\n");
        return;
    }

    students[*count] = s;
    (*count)++;
    printf("Student %s added successfully.\n", s.name);
}

/* Function: SEARCH - by ID or by name */
void searchStudent(Student students[], int count) {
    int choice;

    printf("\nSearch by:\n");
    printf("1. Student ID\n");
    printf("2. Name\n");
    printf("Choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int id;
        printf("Enter ID: ");
        scanf("%d", &id);

        int index = findById(students, count, id);
        if (index == -1) {
            printf("No student found with ID %d.\n", id);
        } else {
            printf("Found:\n");
            printStudent(students[index]);
        }
    } else if (choice == 2) {
        char target[50];
        int found = 0;

        printf("Enter name (or part of it): ");
        scanf(" %49[^\n]", target);

        for (int i = 0; i < count; i++) {
            if (strstr(students[i].name, target) != NULL) {
                printStudent(students[i]);
                found++;
            }
        }

        if (found == 0) {
            printf("No student found matching \"%s\".\n", target);
        } else {
            printf("%d match(es) found.\n", found);
        }
    } else {
        printf("Invalid search option.\n");
    }
}

/* Function: display every student */
void displayAll(Student students[], int count) {
    if (count == 0) {
        printf("No records yet.\n");
        return;
    }

    printf("\n--- All Students (%d) ---\n", count);
    for (int i = 0; i < count; i++) {
        printStudent(students[i]);
    }
}

/* Function: update a student's GPA */
void updateGpa(Student students[], int count) {
    int id;
    double newGpa;

    printf("Enter student ID to update: ");
    scanf("%d", &id);

    int index = findById(students, count, id);
    if (index == -1) {
        printf("No student found with ID %d.\n", id);
        return;
    }

    printf("Enter new GPA: ");
    scanf("%lf", &newGpa);

    if (newGpa < 0.0 || newGpa > 4.0) {
        printf("Invalid GPA.\n");
        return;
    }

    students[index].gpa = newGpa;
    printf("GPA updated for %s.\n", students[index].name);
}

/* Function: delete a student by shifting the array left */
void deleteStudent(Student students[], int *count) {
    int id;

    printf("Enter student ID to delete: ");
    scanf("%d", &id);

    int index = findById(students, *count, id);
    if (index == -1) {
        printf("No student found with ID %d.\n", id);
        return;
    }

    printf("Deleted %s.\n", students[index].name);

    for (int i = index; i < *count - 1; i++) {
        students[i] = students[i + 1];
    }
    (*count)--;
}

/* Function: menu loop */
void runRecords(Student students[], int *count) {
    int choice;

    do {
        printf("\n--- Student Records Menu ---\n");
        printf("1. Add student\n");
        printf("2. Search student\n");
        printf("3. Display all\n");
        printf("4. Update GPA\n");
        printf("5. Delete student\n");
        printf("6. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            addStudent(students, count);
        } else if (choice == 2) {
            searchStudent(students, *count);
        } else if (choice == 3) {
            displayAll(students, *count);
        } else if (choice == 4) {
            updateGpa(students, *count);
        } else if (choice == 5) {
            deleteStudent(students, count);
        } else if (choice == 6) {
            printf("Goodbye.\n");
        } else {
            printf("Invalid choice.\n");
        }
    } while (choice != 6);
}

int main() {
    /* Array of Student structs, plus a count of how many are in use */
    Student students[maxStudents];
    int count = 0;

    runRecords(students, &count);
    return 0;
}
