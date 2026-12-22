#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAX_MOVIES 20
#define MAX_TITLE_LENGTH 50
#define MAX_LINE 100

// Reads titles from movies.txt, one title per line.
// Returns how many movies were loaded (0 if the file can't be opened).
int loadMovies(char movies[MAX_MOVIES][MAX_TITLE_LENGTH])
{
    FILE *file = fopen("movies.txt", "r");
    int count = 0;

    if (file == NULL)
    {
        printf("Error: could not open movies.txt.\n");
        return 0;
    }

    while (count < MAX_MOVIES && fgets(movies[count], MAX_TITLE_LENGTH, file) != NULL)
    {
        // fgets keeps the '\n' at the end of the line, so cut it off
        movies[count][strcspn(movies[count], "\n")] = '\0';
        count++;
    }

    fclose(file);
    return count;
}

// Prints the banner and the numbered list of movies.
void printMovieMenu(char movies[MAX_MOVIES][MAX_TITLE_LENGTH], int count)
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

// Keeps asking until the user types one whole number from min to max.
// Letters, extra text ("5abc") and out-of-range numbers are rejected.
int readChoice(int min, int max)
{
    char line[MAX_LINE];
    int choice;
    char extra;

    while (1)
    {
        printf("Your choice: ");

        // Read the whole line, so nothing is left behind for the next read
        if (fgets(line, MAX_LINE, stdin) == NULL)
            return min; // input ended: treat it as Exit

        // sscanf returns 1 only if there is a number and nothing after it
        if (sscanf(line, "%d %c", &choice, &extra) == 1 && choice >= min && choice <= max)
            return choice;

        printf("Invalid input. Please enter a number from %d to %d.\n", min, max);
    }
}

// Prints the title and column names of the showtimes table for one movie.
void printShowtimesHeader(const char title[])
{
    printf("\n----------------------- %s -----------------------\n\n", title);
    printf("       SESSIONS    CINEMA    HALL    FORMAT     PRICE\n");
}

int main(void)
{
    char movies[MAX_MOVIES][MAX_TITLE_LENGTH];
    int count = loadMovies(movies);
    int choice;

    if (count == 0)
    {
        printf("No movies to show. Exiting program.\n");
        return 1;
    }

    printMovieMenu(movies, count);
    choice = readChoice(0, count);

    if (choice == 0)
    {
        printf("Exiting program.\n");
        return 0;
    }

    printShowtimesHeader(movies[choice - 1]);
    return 0;
}
