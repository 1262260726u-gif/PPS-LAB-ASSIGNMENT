#include <stdio.h>

struct Student {
    int rollNo;
    char name[50];
    float marks[3];
    float total;
    float percentage;
    char grade;
};

int main() {
    int n, i, j;
    printf("Enter the number of students: ");
    scanf("%d", &n);

    struct Student s[n];

    for (i = 0; i < n; i++) {
        printf("\nEnter details for Student %d:\n", i + 1);
        printf("Roll Number: ");
        scanf("%d", &s[i].rollNo);
        getchar(); // Consume newline
        printf("Name: ");
        fgets(s[i].name, sizeof(s[i].name), stdin);
        
        // Remove trailing newline from name
        for (j = 0; s[i].name[j] != '\0'; j++) {
            if (s[i].name[j] == '\n') {
                s[i].name[j] = '\0';
                break;
            }
        }

        s[i].total = 0;
        printf("Enter marks for 3 subjects (out of 100): ");
        for (j = 0; j < 3; j++) {
            scanf("%f", &s[i].marks[j]);
            s[i].total += s[i].marks[j];
        }

        s[i].percentage = s[i].total / 3.0;

        if (s[i].percentage >= 75)
            s[i].grade = 'A';
        else if (s[i].percentage >= 60)
            s[i].grade = 'B';
        else if (s[i].percentage >= 40)
            s[i].grade = 'C';
        else
            s[i].grade = 'F';
    }

    printf("\n--- Student Results ---\n");
    printf("Roll No\tName\t\tTotal\tPercentage\tGrade\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%-15s\t%.2f\t%.2f%%\t\t%c\n", 
               s[i].rollNo, s[i].name, s[i].total, s[i].percentage, s[i].grade);
    }

    return 0;
}