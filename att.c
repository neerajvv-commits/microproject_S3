#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_NAME 50
#define MAX_STATUS 10
#define MAX_DATE 20

typedef struct {
    char name[MAX_NAME];
    int rollNo;
    char status[MAX_STATUS];
} Student;

void setStudent(Student *s, char *name, int rollNo) {
    strcpy(s->name, name);
    s->rollNo = rollNo;
    strcpy(s->status, "Absent");
}

void markAttendance(Student *s, int cpuDelay) {
    char input;
    printf("Mark attendance for %s (P=Present, A=Absent): ", s->name);
    scanf(" %c", &input);

    if(input == 'P' || input == 'p')
        strcpy(s->status, "Present");
    else
        strcpy(s->status, "Absent");

    usleep(cpuDelay * 1000);
}

void displayStudent(Student *s) {
    printf("%d - %s : %s\n", s->rollNo, s->name, s->status);
}

int isPresent(Student *s) {
    return (strcmp(s->status, "Present") == 0);
}

int main() {
    int n, cpuChoice, cpuDelay;
    FILE *file;
    char date[MAX_DATE];

    // Ask for date
    printf("Enter date (DD/MM/YYYY): ");
    scanf(" %[^\n]s", date);

    // CPU selection
    printf("Choose CPU type:\n1. Slow\n2. Medium\n3. Fast\nEnter choice: ");
    scanf("%d", &cpuChoice);

    if(cpuChoice == 1) cpuDelay = 1000;
    else if(cpuChoice == 2) cpuDelay = 500;
    else cpuDelay = 200;

    printf("\nEnter number of students: ");
    scanf("%d", &n);

    Student students[n];

    for(int i = 0; i < n; i++) {
        char name[MAX_NAME];
        int rollNo;
        printf("\nEnter name of student %d: ", i+1);
        scanf(" %[^\n]s", name);
        printf("Enter roll number: ");
        scanf("%d", &rollNo);
        setStudent(&students[i], name, rollNo);
    }

    for(int i = 0; i < n; i++) {
        markAttendance(&students[i], cpuDelay);
    }

    int presentCount = 0;
    printf("\n------ Attendance Report ------\n");
    for(int i = 0; i < n; i++) {
        displayStudent(&students[i]);
        if(isPresent(&students[i]))
            presentCount++;
    }

    int absentCount = n - presentCount;
    double percentage = (presentCount * 100.0) / n;

    printf("\nTotal Students: %d\n", n);
    printf("Present: %d\n", presentCount);
    printf("Absent: %d\n", absentCount);
    printf("Attendance Percentage: %.2f%%\n", percentage);

    // Append report to file
    file = fopen("attendance_report.txt", "a");
    if(file == NULL) {
        printf("Error opening report file!\n");
        return 1;
    }

    fprintf(file, "\n------ Attendance Report ------\n");
    fprintf(file, "Date: %s\n", date);
    for(int i = 0; i < n; i++) {
        fprintf(file, "%d - %s : %s\n", students[i].rollNo, students[i].name, students[i].status);
    }
    fprintf(file, "\nTotal Students: %d\n", n);
    fprintf(file, "Present: %d\nAbsent: %d\n", presentCount, absentCount);
    fprintf(file, "Attendance Percentage: %.2f%%\n", percentage);
    fprintf(file, "Simulated CPU delay: %d ms per student\n", cpuDelay);
    fprintf(file, "-------------------------------\n");

    fclose(file);
    printf("\nAttendance report appended to 'attendance_report.txt' successfully!\n");

    return 0;
}
