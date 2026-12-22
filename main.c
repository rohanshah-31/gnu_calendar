#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>



char CAL[13][9] = {"", "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};

// ========================= HELPER =========================
int get_year(const struct tm *date) {
    return date->tm_year + 1900;
}

int get_month(const struct tm *date) {
    return date->tm_mon + 1;
}

int get_day(const struct tm *date) {
    return date->tm_mday;
}

int get_year_tm(int year) {
    return year - 1900;
}

int get_month_tm(int month) {
    return month - 1;
}

// ========================= FUNCTIONS =========================

int first_weekday(int year, int month) {
    struct tm date = {0};

    date.tm_year = get_year_tm(year);
    date.tm_mon = get_month_tm(month);
    date.tm_mday = 1;

    mktime(&date);
    return date.tm_wday;
}

int days_in_month(int year, int month) {
    struct tm date = {0};

    date.tm_year = get_year_tm(year);
    date.tm_mon = get_month_tm(month) + 1;
    date.tm_mday = 0;

    mktime(&date);
    return date.tm_mday;
}

void print_month(int year, int month, const struct tm *now) {
    int total_days = days_in_month(year, month);
    int first_day = first_weekday(year, month);
    int month_now = get_month(now);
    int year_now = get_year(now);
    int day_now = get_day(now);

    int is_current_month = year == year_now && month == month_now;

    printf("      %s\n", CAL[month]);
    printf("Su Mo Tu We Th Fr Sa\n");

    for (int i = 0; i < first_day; i++)
        printf("   ");

    for (int day = 1; day <= total_days; day++) {
        if (is_current_month && day == day_now)
            printf("%s%2d%s ", "\033[7m", day, "\033[0m");
        else 
            printf("%2d ", day);

        if ((day + first_day) % 7 == 0 || day == total_days)
            printf("\n");
    }
}

void buffer_month(int year, int month, const struct tm *now, char buffer[7][22]) {
    int total_days = days_in_month(year, month);
    int first_day = first_weekday(year, month);
    int month_now = get_month(now);
    int year_now = get_year(now);
    int day_now = get_day(now);
    int is_current_month = year == year_now && month == month_now;
    
    
    for (int i = 0; i < 7; i++) {
        memset(buffer[i], ' ', 21);
        buffer[i][21] = '\0';
    }
    strcpy(buffer[0], "Su Mo Tu We Th Fr Sa ");
    
    int curr_row = 1;
    int col = first_day;

    for (int day = 1; day <= total_days; day++) {
        int offset = col * 3;
        if (day < 10) {
            buffer[curr_row][offset] = ' ';
            buffer[curr_row][offset+1] = '0' + day;
        } else {
            buffer[curr_row][offset] = '0' + (day / 10);
            buffer[curr_row][offset+1] = '0' + (day % 10);
        }
        buffer[curr_row][offset + 2] = ' ';
        col++;
        
        if (col == 7) {
            col = 0;
            curr_row++;
        }
    }
}

void print_year(int year, const struct tm *now) {

    printf("\n\n                                %d\n", year);
    for (int month = 1; month <= 12; month += 3) {
        printf("       %s              %s              %s\n", CAL[month], CAL[month+1], CAL[month+2]);
        char b1[7][22], b2[7][22], b3[7][22];

        buffer_month(year, month, now, b1);
        buffer_month(year, month + 1, now, b2);
        buffer_month(year, month + 2, now, b3);
        
        for (int row = 0; row < 7; row++)
            printf("%s %s %s\n", b1[row], b2[row], b3[row]);

        printf("\n");
    }
}


// ========================= MAIN =========================

int main(int argc, char* argv[]) {
    int year = 0, month = 0;

    time_t now_t = time(NULL);
    struct tm *now = localtime(&now_t);
    
    switch (argc) {
        case 1:
            year = get_year(now);
            month  = get_month(now);
            break;
        case 2:
            year = (int) strtol(argv[1], NULL, 10);
            break;
        case 3:
            month = (int) strtol(argv[1], NULL, 10);
            year = (int) strtol(argv[2], NULL, 10);
            break;
    }

    if (month) {
        print_month(year, month, now);
    } else {
        print_year(year, now);
    }

    return 0;
}