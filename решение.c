#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAXPLAYERS 10
#define WINW 80
#define WINH 10

typedef struct
{
    float x;
    float y;
    char name;
} Point;

typedef struct
{
    char fam[30];
    int den;
    int mes;
    int god;
    char club[30];
    char amplua[30];
    int games;
    char place[30];
} Footballer;

int put_point(Point z);
float dist(Point z, Point w);
Point seredina(Point z, Point w);
int chetvert(Point z);
int centerline(char res[], const char text[]);
int checkdata(int d, int m, int y, int tekyear);
int vozrast(int d, int m, int y, int ty, int tm, int td);
int is_defender(const char* amplua);

int main()
{
    int choice, i, n, found, ty, tm, td, age;
    Point p1, p2, mid;

    time_t t;
    struct tm* mytime = NULL;
    char msg1[120], msg2[120], line1[200], line2[200], border[WINW + 1];

    const char* mesnames[12] = {
        "января", "февраля", "марта", "апреля", "мая", "июня",
        "июля", "августа", "сентября", "октября", "ноября", "декабря"
    };

    Footballer team[MAXPLAYERS];

    setlocale(LC_CTYPE, "RUS");
	system("chcp 1251 > nul");

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА 18 (СТРУКТУРЫ) =====\n");
        printf("1 - Задание 1 (Точки на плоскости)\n");
        printf("2 - Задание 2 (Текущее время, п.3 и окно 80x10)\n");
        printf("3 - Задание 3 (Одна структура)\n");
        printf("4 - ДЗ / Вариант 21 (Футболисты)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка ввода.\n");
            return 0;
        }

        if (choice >= 2 && choice <= 4)
        {
            t = time(NULL);
            mytime = localtime(&t);
            if (mytime == NULL)
            {
                printf("Не удалось получить системное время.\n");
                continue;
            }
            ty = mytime->tm_year + 1900;
            tm = mytime->tm_mon + 1;
            td = mytime->tm_mday;
        }

        switch (choice)
        {
        case 1:
            printf("\nВведите первую точку (имя x y): ");
            if (scanf(" %c %f %f", &p1.name, &p1.x, &p1.y) != 3) { printf("Ошибка ввода.\n"); break; }
            printf("Введите вторую точку (имя x y): ");
            if (scanf(" %c %f %f", &p2.name, &p2.x, &p2.y) != 3) { printf("Ошибка ввода.\n"); break; }

            printf("\n");
            put_point(p1);
            put_point(p2);
            printf("Расстояние между точками: %.2f\n", dist(p1, p2));
            mid = seredina(p1, p2);
            printf("Середина отрезка: ");
            put_point(mid);
            break;

        case 2:
            sprintf(msg1, " Московское время %02d:%02d:%02d ", mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
            sprintf(msg2, " Сегодня %d %s ", td, mesnames[mytime->tm_mon]);

            for (i = 0; i < WINW; i++) border[i] = '*';
            border[WINW] = '\0';

            if (centerline(line1, msg1) == 0 || centerline(line2, msg2) == 0)
            {
                printf("Сообщение слишком длинное для окна.\n");
                break;
            }

            printf("\n");
            for (i = 1; i <= WINH; i++)
            {
                if (i == 4) printf("%s\n", line1);
                else if (i == 6) printf("%s\n", line2);
                else printf("%s\n", border);
            }
            break;

        case 3:
            printf("\nВведите данные одного футболиста:\n");
            printf("Фамилия: "); scanf("%29s", team[0].fam);
            printf("Дата рождения (день месяц год): ");
            if (scanf("%d %d %d", &team[0].den, &team[0].mes, &team[0].god) != 3 ||
                checkdata(team[0].den, team[0].mes, team[0].god, ty) == 0)
            {
                printf("Некорректная дата рождения.\n");
                break;
            }
            printf("Клуб: "); scanf("%29s", team[0].club);
            printf("Амплуа: "); scanf("%29s", team[0].amplua);
            printf("Количество игр: "); scanf("%d", &team[0].games);
            printf("Место рождения: "); scanf("%29s", team[0].place);

            printf("\n--- Карточка футболиста ---\n");
            printf("Фамилия: %s\n", team[0].fam);
            printf("Дата рождения: %02d.%02d.%04d\n", team[0].den, team[0].mes, team[0].god);
            printf("Клуб: %s\n", team[0].club);
            printf("Амплуа: %s\n", team[0].amplua);
            printf("Игр: %d\n", team[0].games);
            printf("Место рождения: %s\n", team[0].place);
            break;

        case 4:
            printf("\nВведите количество футболистов (5..%d): ", MAXPLAYERS);
            if (scanf("%d", &n) != 1 || n < 5 || n > MAXPLAYERS)
            {
                printf("Ошибка: количество записей должно быть от 5 до %d\n", MAXPLAYERS);
                break;
            }

            for (i = 0; i < n; i++)
            {
                printf("\nФутболист %d:\n", i + 1);
                printf("Фамилия: "); scanf("%29s", team[i].fam);
                printf("Дата рождения (день месяц год): ");
                if (scanf("%d %d %d", &team[i].den, &team[i].mes, &team[i].god) != 3 ||
                    checkdata(team[i].den, team[i].mes, team[i].god, ty) == 0)
                {
                    printf("Некорректная дата рождения.\n");
                    break;
                }
                printf("Клуб: "); scanf("%29s", team[i].club);
                printf("Амплуа: "); scanf("%29s", team[i].amplua);
                printf("Количество игр: "); scanf("%d", &team[i].games);
                printf("Место рождения: "); scanf("%29s", team[i].place);
            }
            if (i < n) break;

            printf("\nСведения о защитниках (младше 20 лет и >40 матчей):\n");
            found = 0;
            for (i = 0; i < n; i++)
            {
                age = vozrast(team[i].den, team[i].mes, team[i].god, ty, tm, td);
                if (is_defender(team[i].amplua) && age < 20 && team[i].games > 40)
                {
                    printf("- %s | Клуб: %s | Игр: %d | Место: %s (Возраст: %d)\n",
                        team[i].fam, team[i].club, team[i].games, team[i].place, age);
                    found = 1;
                }
            }
            if (found == 0)
            {
                printf("Подходящих футболистов не найдено.\n");
            }
            break;

        case 0:
            printf("Завершение работы.\n");
            break;

        default:
            printf("Ошибка: неверный пункт меню.\n");
            break;
        }
    } while (choice != 0);
    return 0;
}

int put_point(Point z)
{
    int q = chetvert(z);
    printf("point %c (%.1f, %.1f): ", z.name, z.x, z.y);
    if (q == 0) printf("на оси координат\n");
    else printf("четверть %d\n", q);
    return 0;
}

float dist(Point z, Point w)
{
    return sqrtf((w.x - z.x) * (w.x - z.x) + (w.y - z.y) * (w.y - z.y));
}

Point seredina(Point z, Point w)
{
    Point m;
    m.name = 'M';
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    return m;
}

int chetvert(Point z)
{
    if (z.x > 0 && z.y > 0) return 1;
    if (z.x < 0 && z.y > 0) return 2;
    if (z.x < 0 && z.y < 0) return 3;
    if (z.x > 0 && z.y < 0) return 4;
    return 0;
}

int centerline(char res[], const char text[])
{
    int symbols = (int)strlen(text), i, left, right, pos = 0;

    if (symbols > WINW) return 0;

    left = (WINW - symbols) / 2;
    right = WINW - symbols - left;

    for (i = 0; i < left; i++) res[pos++] = '*';
    for (i = 0; text[i] != '\0'; i++) res[pos++] = text[i];
    for (i = 0; i < right; i++) res[pos++] = '*';
    res[pos] = '\0';
    return 1;
}

int checkdata(int d, int m, int y, int tekyear)
{
    return (m >= 1 && m <= 12 && d >= 1 && d <= 31 && y >= 1900 && y <= tekyear);
}

int vozrast(int d, int m, int y, int ty, int tm, int td)
{
    int age = ty - y;
    if (tm < m || (tm == m && td < d))
    {
        age--;
    }
    return age;
}

int is_defender(const char* amplua)
{
    char temp[30];
    int i = 0;

    while (amplua[i] != '\0' && i < 29)
    {
        temp[i] = (char)tolower((unsigned char)amplua[i]);
        i++;
    }
    temp[i] = '\0';

    if (strstr(temp, "защитник") != NULL)
    {
        return 1;
    }
    return 0;
}