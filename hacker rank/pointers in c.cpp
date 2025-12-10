#include <stdlib.h>

void update(int *a, int *b) {
    int x = *a;
    int y = *b;

    *a = x + y;                      // sum
    *b = (x > y) ? (x - y) : (y - x); // absolute difference
}

int main() {
    int a, b;
    scanf("%d", &a);
    scanf("%d", &b);

    update(&a, &b);

    printf("%d\n%d", a, b);

    return 0;
}

