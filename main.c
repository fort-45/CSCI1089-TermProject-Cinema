// Banner, movie list and file loading: finished with AI help (Claude), based on my own draft
#include <stdio.h>
#include <string.h>

#define MAX_MOVIES 20
#define MAX_TITLE_LENGTH 50

// Fills the array with 6 default movies and returns how many were added
int loadDefaultMovies(char movies[MAX_MOVIES][MAX_TITLE_LENGTH])
{
    strcpy(movies[0], "Dune: Part Three");
    strcpy(movies[1], "The Hunger Games: Sunrise on the Reaping");
    strcpy(movies[2], "The Cat in the Hat");
    strcpy(movies[3], "Violent Night 2");
    strcpy(movies[4], "2 Aile Arasinda");
    strcpy(movies[5], "44");
    return 6;
}

// Reads titles from movies.txt. If the file can't be opened, uses the defaults.
// Returns how many movies were loaded.
int loadMovies(char movies[MAX_MOVIES][MAX_TITLE_LENGTH])
{
    FILE *file = fopen("movies.txt", "r");
    int count = 0;

    if (file == NULL)
    {
        printf("Error opening movies.txt. Loading default movies.\n");
        return loadDefaultMovies(movies);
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

int main(void)
{
    char movies[MAX_MOVIES][MAX_TITLE_LENGTH];
    int count = loadMovies(movies);

    printf("==============================================\n");
    printf("            C I N E F U T U R E\n");
    printf("==============================================\n");
    printf("  NOW SHOWING\n\n");
    for (int i = 0; i < count; i++)
        printf("   [%d]  %s\n", i + 1, movies[i]);
    printf("\n   [0]  Exit\n");
    printf("----------------------------------------------\n");
    return 0;
}