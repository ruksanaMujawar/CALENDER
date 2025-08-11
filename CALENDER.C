#include <stdio.h>

// Function to get the number of days in a month
int getNumberOfDays(int month, int year) {
    // For months with 31 days
    if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12) {
        return 31;
    }
    // For months with 30 days
    else if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    // For February, check if it's a leap year
    else if (month == 2) {
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
            return 29;  // Leap year
        } else {
            return 28;  // Non-leap year
        }
    }
    return 0;  // Invalid month
}

// Function to calculate the day of the week for the 1st of the month
int getFirstDayOfMonth(int month, int year) {
    int d, m, y;

    // Adjust month and year for January and February
    if (month <= 2) {
        month += 12;
        year--;
    }

    // Zeller's congruence algorithm
    d = 1;  // We're looking for the 1st day of the month
    m = month;
    y = year;

    int k = y % 100;
    int j = y / 100;

    // Zeller's algorithm formula
    int h = (d + (13 * (m + 1)) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;

    return h;
}

// Function to print the calendar for a given month and year
void printCalendar(int month, int year) {
    // Days of the week
    const char *daysOfWeek[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

    int daysInMonth = getNumberOfDays(month, year);
    int firstDay = getFirstDayOfMonth(month, year);

    // Print the month and year
    printf("\n\t\t\t   Calendar - %d/%d\n", month, year);
    printf("\n--------------------------------------------\n");
    for (int i = 0; i < 7; i++) {
        printf("%s\t", daysOfWeek[i]);
    }
    printf("\n--------------------------------------------\n");

    // Print spaces for the first day
    for (int i = 0; i < firstDay; i++) {
        printf("\t");
    }

    // Print the days of the month
    for (int day = 1; day <= daysInMonth; day++) {
        printf("%d\t", day);
        if ((firstDay + day) % 7 == 0) {
            printf("\n");
        }
    }

    printf("\n--------------------------------------------\n");
}

int main() {
    int month, year;

    // Get user input for month and year
    printf("Enter the month (1-12): ");
    scanf("%d", &month);
    printf("Enter the year (e.g., 2023): ");
    scanf("%d", &year);

    // Print the calendar for the given month and year
    printCalendar(month, year);

    return 0;
}

