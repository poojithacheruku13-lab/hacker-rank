#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    scanf("%d", &n);

    // allocate memory dynamically
    int *arr = (int*)malloc(n * sizeof(int));

    // read the elements
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // calculate sum
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }

    // print sum
    printf("%d", sum);

    // free memory
    free(arr);

    return 0;
}

