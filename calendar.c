#include <stdio.h>

// Function to check if a year is a leap year
int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Function to get the starting day of the week for Jan 1 of the given year (0=Sun, 1=Mon, ..., 6=Sat)
int getFirstDayOfYear(int year) {
    int day = (year - 1) * 365 + (year - 1) / 4 - (year - 1) / 100 + (year - 1) / 400 + 1;
    return day % 7;
}

int main() {
    int year, month, day, daysInMonth, weekDay;
    char *months[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    printf("Enter the year: ");
    scanf("%d", &year);

    if (isLeapYear(year)) {
        monthDays[1] = 29;
    }

    weekDay = getFirstDayOfYear(year);

    printf("\n================ CALENDAR FOR %d ================\n", year);

    for (month = 0; month < 12; month++) {
        daysInMonth = monthDays[month];

        printf("\n  ------------ %s ------------\n", months[month]);
        printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

        // Print leading spaces for the first week
        for (int space = 0; space < weekDay; space++) {
            printf("     ");
        }

        // Print all days of the month
        for (day = 1; day <= daysInMonth; day++) {
            printf("%5d", day);
            weekDay++;
            if (weekDay > 6) {
                weekDay = 0;
                printf("\n");
            }
        }
        if (weekDay != 0) {
            printf("\n");
        }
    }

    return 0;
}