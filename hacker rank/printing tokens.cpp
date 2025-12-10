#include <stdio.h>
#include <string.h>

int main() {
    char s[1000];

    // Read the entire sentence (including spaces)
    fgets(s, sizeof(s), stdin);

    // Split the sentence into words using strtok
    char *word = strtok(s, " ");

    while (word != NULL) {
        printf("%s\n", word);
        word = strtok(NULL, " ");
    }

    return 0;
}

