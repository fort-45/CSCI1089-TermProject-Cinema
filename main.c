#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 20
#define MAX_NAME_LENGTH 50
#define MAX_LINE 100
#define DEFAULT_PRICE 5.0

// load names from a file, returns count
int loadList(const char filename[], char list[MAX_ITEMS][MAX_NAME_LENGTH])
{
    FILE *file = fopen(filename, "r");
    char line[MAX_NAME_LENGTH];
    int count = 0;

    if (file == NULL)
    {
        printf("Error: could not open %s.\n", filename);
        return 0;
    }

    while (count < MAX_ITEMS && fgets(line, MAX_NAME_LENGTH, file) != NULL)
    {
        // remove newline
        line[strcspn(line, "\n")] = '\0';

        if (strlen(line) > 0)
        {
            strcpy(list[count], line);
            count++;
        }
    }

    fclose(file);
    return count;
}

// main menu
void printMovieMenu(char movies[MAX_ITEMS][MAX_NAME_LENGTH], int count)
{
    printf("==============================================\n");
    printf("            C I N E F U T U R E\n");
    printf("==============================================\n");
    printf("  NOW SHOWING\n\n");
    for (int i = 0; i < count; i++)
        printf("   [%d]  %s\n", i + 1, movies[i]);
    printf("\n   [0]  Exit\n");
    printf("----------------------------------------------\n");
}

// ask until a valid number is entered
int readChoice(int min, int max)
{
    char line[MAX_LINE];
    int choice;
    char extra;

    while (1)
    {
        printf("Your choice: ");

        if (fgets(line, MAX_LINE, stdin) == NULL)
            return min;

        // only a number, no letters
        if (sscanf(line, "%d %c", &choice, &extra) == 1 && choice >= min && choice <= max)
            return choice;

        printf("Invalid input. Please enter a number from %d to %d.\n", min, max);
    }
}

// table header
void printShowtimesHeader(const char title[])
{
    printf("\n----------------------- %s -----------------------\n\n", title);
    printf("  %-10s %-15s %-12s %-8s %s\n", "SESSIONS", "CINEMA", "HALL", "FORMAT", "PRICE");
    printf("  ---------------------------------------------------------\n");
}

// table rows (sessions will be added later)
void printShowtimesRows(char cinemas[MAX_ITEMS][MAX_NAME_LENGTH], int cinemaCount,
                        char halls[MAX_ITEMS][MAX_NAME_LENGTH], int hallCount)
{
    for (int c = 0; c < cinemaCount; c++)
    {
        for (int h = 0; h < hallCount; h++)
            printf("  %-10s %-15s %-12s %-8s %.2f AZN\n", "-", cinemas[c], halls[h], "-", DEFAULT_PRICE);
    }
}

int main(void)
{
    char movies[MAX_ITEMS][MAX_NAME_LENGTH];
    char cinemas[MAX_ITEMS][MAX_NAME_LENGTH];
    char halls[MAX_ITEMS][MAX_NAME_LENGTH];
    int movieCount = loadList("movies.txt", movies);
    int cinemaCount = loadList("cinemas.txt", cinemas);
    int hallCount = loadList("halls.txt", halls);
    int choice;

    if (movieCount == 0 || cinemaCount == 0 || hallCount == 0)
    {
        printf("Missing data files. Exiting program.\n");
        return 1;
    }

    printMovieMenu(movies, movieCount);
    choice = readChoice(0, movieCount);

    if (choice == 0)
    {
        printf("Exiting program.\n");
        return 0;
    }

    printShowtimesHeader(movies[choice - 1]);
    printShowtimesRows(cinemas, cinemaCount, halls, hallCount);
    return 0;
}
