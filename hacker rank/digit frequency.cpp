#include <stdio.h>
#include <string.h>

int main() {
    char s[10000];
    int freq[10] = {0};

    // read input string
    scanf("%s", s);

    // calculate digit frequencies
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= '0' && s[i] <= '9') {
            freq[s[i] - '0']++;  // convert char digit to index
        }
    }

    // print frequencies
    for (int i = 0; i < 10; i++) {
        printf("%d ", freq[i]);
    }

    return 0;
}

