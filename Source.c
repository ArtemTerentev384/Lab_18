#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

struct point {
    float x;
    float y;
    char name;
};

typedef struct point Point;
void NumberOne();
void put_point(Point z);
float dist(Point z, Point w);
Point midpoint(Point z, Point w);
int get_quarter(Point p);

void print_centered(const char* text);
void print_border();
void NumberTwo();

void HomeWork();


int main() {
    setlocale(LC_ALL, "Russian");
    //NumberOne();
    NumberTwo();
    HomeWork();

    return 0;
}

void put_point(Point z) {
    printf("point %c (%.1f, %.1f)\n", z.name, z.x, z.y);
}

float dist(Point z, Point w) {
    return sqrtf((w.x - z.x) * (w.x - z.x) + (w.y - z.y) * (w.y - z.y));
}

Point midpoint(Point z, Point w) {
    Point m;
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    m.name = 'M';
    return m;
}

int get_quarter(Point p) {
    if (p.x == 0.0f || p.y == 0.0f) {
        return 0;
    }
    if (p.x > 0.0f && p.y > 0.0f) return 1;
    if (p.x < 0.0f && p.y > 0.0f) return 2;
    if (p.x < 0.0f && p.y < 0.0f) return 3;
    if (p.x > 0.0f && p.y < 0.0f) return 4;

    return -1;
}

void NumberOne() {
    Point a = { 1.0f, 2.0f, 'A' };
    Point b;
    b.name = 'B';
    b.x = 5.0f;
    b.y = -3.0f;

    printf("Исходные точки:\n");
    put_point(a);
    put_point(b);

    float d = dist(a, b);
    printf("\nРасстояние между точками A и B: %.3f\n", d);

    Point m = midpoint(a, b);
    printf("\nСередина отрезка:\n");
    put_point(m);

    printf("\nОпределение координатных четвертей:\n");
    printf("Точка %c находится в четверти: %d\n", a.name, get_quarter(a));
    printf("Точка %c находится в четверти: %d\n", b.name, get_quarter(b));
    printf("Точка %c находится в четверти: %d\n", m.name, get_quarter(m));

    system("pause");
}


const char* days_of_week[] = {
    "воскресенье", "понедельник", "вторник", "среда",
    "четверг", "пятница", "суббота"
};

const char* months[] = {
    "января", "февраля", "марта", "апреля", "мая", "июня",
    "июля", "августа", "сентября", "октября", "ноября", "декабря"
};

const char* seasons[] = {
    "зима", "зима", "весна", "весна", "весна",
    "лето", "лето", "лето", "осень", "осень", "осень", "зима"
};

const char* roman_months[] = {
    "I", "II", "III", "IV", "V", "VI",
    "VII", "VIII", "IX", "X", "XI", "XII"
};

void print_centered(const char* text) {
    int len = strlen(text);
    int total_padding = 80 - len;
    int left_padding = total_padding / 2;
    int right_padding = total_padding - left_padding;

    if (total_padding < 0) {
        printf(" %s \n", text);
        return;
    }

    char buffer[256];
    sprintf(buffer, "%*s%s%*s", left_padding, "", text, right_padding, "");
    printf(" %s \n", buffer);
}

void print_border() {
    printf(" ");
    for (int i = 0; i < 78; i++) {
        printf("-");
    }
    printf("\n");
}

void NumberTwo() {
    struct tm* mytime;
    time_t t;

    t = time(NULL);

    mytime = localtime(&t);

    char str[256];

    printf("\n");
    print_border();

    sprintf(str, "Московское время %02d:%02d:%02d", mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
    print_centered(str);
    print_border();

    sprintf(str, "1. День недели: %s", days_of_week[mytime->tm_wday]);
    print_centered(str);

    sprintf(str, "2. Дата: %02d.%02d.%d", mytime->tm_mday, mytime->tm_mon + 1, mytime->tm_year + 1900);
    print_centered(str);

    sprintf(str, "3. Дата: %d %s", mytime->tm_mday, months[mytime->tm_mon]);
    print_centered(str);

    sprintf(str, "4. Сегодня %d-й день %d-го года", mytime->tm_yday + 1, mytime->tm_year + 1900);
    print_centered(str);

    int days_to_sunday = (7 - mytime->tm_wday) % 7;
    int hours_to_sunday = (24 - mytime->tm_hour) % 24;
    sprintf(str, "5. До воскресенья %d дн. и %d час.", days_to_sunday, hours_to_sunday);
    print_centered(str);

    int first_lesson_min = 8 * 60 + 30;
    int current_min = mytime->tm_hour * 60 + mytime->tm_min;
    int diff = current_min - first_lesson_min;
    if (diff < 0) diff = 0;
    int h_passed = diff / 60;
    int m_passed = diff % 60;
    sprintf(str, "6. С первой пары прошло %d ч. %d мин.", h_passed, m_passed);
    print_centered(str);

    int m_to_ny = 12 - (mytime->tm_mon + 1);
    int d_to_ny = 31 - mytime->tm_mday;
    int days_in_month[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if ((mytime->tm_year + 1900) % 4 == 0) days_in_month[1] = 29;

    int total_days_to_ny = (365 - mytime->tm_yday);
    if (((mytime->tm_year + 1900) % 4 == 0)) total_days_to_ny = 366 - mytime->tm_yday;
    sprintf(str, "7. До Нового года %d мес. и %d дн.", total_days_to_ny / 30, total_days_to_ny % 30);
    print_centered(str);

    int end_lesson_min = 10 * 60;
    int rem_min = end_lesson_min - current_min;
    if (rem_min < 0) rem_min = 0;
    int rem_sec = (rem_min * 60) - mytime->tm_sec;
    if (rem_sec < 0) rem_sec = 0;
    sprintf(str, "8. До конца пары %d мин. и %d сек.", rem_sec / 60, rem_sec % 60);
    print_centered(str);

    int days_to_end_month = days_in_month[mytime->tm_mon] - mytime->tm_mday;
    int months_to_end_year = 11 - mytime->tm_mon;
    sprintf(str, "9. До конца месяца %d дн., до конца года %d мес.", days_to_end_month, months_to_end_year);
    print_centered(str);

    sprintf(str, "10. Месяц %s, год %d", roman_months[mytime->tm_mon], mytime->tm_year + 1900);
    print_centered(str);

    sprintf(str, "11. Время года: %s, год: %02d", seasons[mytime->tm_mon], (mytime->tm_year + 1900) % 100);
    print_centered(str);

    int season_day = 0;
    const char* season_name = "";
    int mon = mytime->tm_mon;

    if (mon == 11 || mon <= 1) {
        season_name = "зимы";
        if (mon == 11) season_day = mytime->tm_mday;
        else if (mon == 0) season_day = 31 + mytime->tm_mday;
        else season_day = 31 + 31 + mytime->tm_mday;
    }
    else if (mon >= 2 && mon <= 4) {
        season_name = "весны";
        if (mon == 2) season_day = mytime->tm_mday;
        else if (mon == 3) season_day = 31 + mytime->tm_mday;
        else season_day = 31 + 30 + mytime->tm_mday;
    }
    else if (mon >= 5 && mon <= 7) {
        season_name = "лета";
        if (mon == 5) season_day = mytime->tm_mday;
        else if (mon == 6) season_day = 30 + mytime->tm_mday;
        else season_day = 30 + 31 + mytime->tm_mday;
    }
    else {
        season_name = "осени";
        if (mon == 8) season_day = mytime->tm_mday;
        else if (mon == 9) season_day = 31 + mytime->tm_mday;
        else season_day = 31 + 30 + mytime->tm_mday;
    }

    sprintf(str, "12. Идет %d день %s", season_day, season_name);
    print_centered(str);

    print_border();
    printf("\n");

    system("pause");
}



struct Novel {
    char title[100];
    char author[100];  
    int pages;         
    float rating;      
    int year;          
};

void HomeWork() {
    int n;
    printf("Введите количество романов для добавления (от 5 до 10): ");
    if (scanf("%d", &n) != 1 || n < 5 || n > 10) {
        printf("Ошибка: количество должно быть от 5 до 10.\n");
        return -1;
    }
    getchar();

    struct Novel* library = (struct Novel*)malloc(n * sizeof(struct Novel));
    if (library == NULL) {
        printf("Ошибка выделения памяти.\n");
        return -1;
    }

    for (int i = 0; i < n; i++) {
        printf("\n--- Ввод романа №%d ---\n", i + 1);

        printf("Название: ");
        fgets(library[i].title, sizeof(library[i].title), stdin);
        library[i].title[strcspn(library[i].title, "\n")] = '\0';

        printf("Автор: ");
        fgets(library[i].author, sizeof(library[i].author), stdin);
        library[i].author[strcspn(library[i].author, "\n")] = '\0';

        printf("Количество страниц: ");
        scanf("%d", &library[i].pages);

        printf("Средняя оценка (от 0 до 10): ");
        scanf("%f", &library[i].rating);

        printf("Год издания: ");
        scanf("%d", &library[i].year);
        getchar();
    }

    printf("\n=========================================================================\n");
    printf("Романы с количеством страниц от 100 до 200 и оценкой больше 5:\n");
    printf("=========================================================================\n");
    printf("%-30s | %-20s | %-6s | %-6s | %-5s\n", "Название", "Автор", "Стр.", "Оценка", "Год");
    printf("-------------------------------------------------------------------------\n");

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (library[i].pages >= 100 && library[i].pages <= 200 && library[i].rating > 5.0f) {
            printf("%-30s | %-20s | %-6d | %-6.2f | %-5d\n",
                library[i].title,
                library[i].author,
                library[i].pages,
                library[i].rating,
                library[i].year);
            found = 1;
        }
    }

    if (!found) {
        printf("Романов, удовлетворяющих условиям, не найдено.\n");
    }
    printf("=========================================================================\n");

    free(library);
}