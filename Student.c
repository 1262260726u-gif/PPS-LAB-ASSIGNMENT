#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    float gpa;
} Student;

void save_records(const char *filename, Student list[], int count) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Failed to open file for writing");
        return;
    }
    fwrite(list, sizeof(Student), count, fp);
    fclose(fp);
}

void print_honor_roll(const char *filename, float min_gpa) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Failed to open file for reading");
        return;
    }

    Student s;
    printf("Students with GPA >= %.2f:\n", min_gpa);
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.gpa >= min_gpa) {
            printf("  ID: %d | Name: %-12s | GPA: %.2f\n", s.id, s.name, s.gpa);
        }
    }
    fclose(fp);
}

int main() {
    Student roster[] = {
        {101, "Aarav", 3.85},
        {102, "Meera", 3.40},
        {103, "Rohan", 3.92},
        {104, "Diya",  3.60}
    };
    int count = sizeof(roster) / sizeof(roster[0]);

    save_records("students.dat", roster, count);
    print_honor_roll("students.dat", 3.70);
    return 0;
}