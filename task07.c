#include <stdio.h>
#include <string.h>

struct Forecast {
    char luckyColor[30];
    int luckyNumber;
    char advice[200];
};

struct User {
    char name[50];
    int day, month, year;
    char zodiac[20];
};

char* getZodiac(int d, int m) {
    if ((m == 3 && d >= 21) || (m == 4 && d <= 19)) return "Aries";
    if ((m == 4 && d >= 20) || (m == 5 && d <= 20)) return "Taurus";
    if ((m == 5 && d >= 21) || (m == 6 && d <= 20)) return "Gemini";
    if ((m == 6 && d >= 21) || (m == 7 && d <= 22)) return "Cancer";
    if ((m == 7 && d >= 23) || (m == 8 && d <= 22)) return "Leo";
    if ((m == 8 && d >= 23) || (m == 9 && d <= 22)) return "Virgo";
    if ((m == 9 && d >= 23) || (m == 10 && d <= 22)) return "Libra";
    if ((m == 10 && d >= 23) || (m == 11 && d <= 21)) return "Scorpio";
    if ((m == 11 && d >= 22) || (m == 12 && d <= 21)) return "Sagittarius";
    if ((m == 12 && d >= 22) || (m == 1 && d <= 19)) return "Capricorn";
    if ((m == 1 && d >= 20) || (m == 2 && d <= 18)) return "Aquarius";
    return "Pisces";
}

void displayHoroscope(struct User *u, struct Forecast f[], int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(u->zodiac, 
           (char*[]){"Aries","Taurus","Gemini","Cancer","Leo","Virgo",
                     "Libra","Scorpio","Sagittarius","Capricorn","Aquarius","Pisces"}[i]) == 0) {
            printf("\nName: %s\nZodiac: %s\nLucky Color: %s\nLucky Number: %d\nAdvice: %s\n",
                   u->name, u->zodiac, f[i].luckyColor, f[i].luckyNumber, f[i].advice);
            break;
        }
    }
}

int main() {
    int n;
    printf("Enter number of users: ");
    scanf("%d", &n);

    struct User users[n];
    struct Forecast forecast[12];

    char *zNames[12] = {"Aries","Taurus","Gemini","Cancer","Leo","Virgo",
                        "Libra","Scorpio","Sagittarius","Capricorn","Aquarius","Pisces"};

    for (int i = 0; i < 12; i++) {
        strcpy(forecast[i].luckyColor, "None");
        forecast[i].luckyNumber = 0;
        strcpy(forecast[i].advice, "No advice yet");
    }

    for (int i = 0; i < n; i++) {
        printf("\nEnter name: ");
        scanf("%s", users[i].name);

        printf("Enter birthdate (DD MM YYYY): ");
        scanf("%d %d %d", &users[i].day, &users[i].month, &users[i].year);

        strcpy(users[i].zodiac, getZodiac(users[i].day, users[i].month));
    }

    int choice;
    while (1) {
        printf("\n1. Show user horoscope\n2. Update zodiac forecast\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int id;
            printf("Enter user number (1 to %d): ", n);
            scanf("%d", &id);
            displayHoroscope(&users[id - 1], forecast, 12);
        }

        else if (choice == 2) {
            int z;
            printf("Choose zodiac index (1-Aries ... 12-Pisces): ");
            scanf("%d", &z);

            printf("Enter lucky color: ");
            scanf("%s", forecast[z - 1].luckyColor);

            printf("Enter lucky number: ");
            scanf("%d", &forecast[z - 1].luckyNumber);

            printf("Enter advice: ");
            scanf(" %[^\n]s", forecast[z - 1].advice);

            printf("Forecast updated.\n");
        }

        else break;
    }

    return 0;
}
