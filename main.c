// Banner and movie list written with AI help (Claude)
#include <stdio.h>

int main(void)
{

    char movies[6][50] = {
        "Dune: Part Three", "The Hunger Games: Sunrise on the Reaping",
        "The Cat in the Hat", "Violent Night 2", "2 Aile Arasinda", "44"
    };

    printf("==============================================\n");
    printf("            C I N E F U T U R E\n");
    printf("==============================================\n");
    printf("  NOW SHOWING\n\n");
    for (int i = 0; i < 6; i++)
        printf("   [%d]  %s\n", i + 1, movies[i]);
    printf("\n   [0]  Exit\n");
    printf("----------------------------------------------\n");
    return 0;
}