#include <stdio.h>

long long findTerm(int n, long long a, long long b, long long c) {
    if (n == 1) return a;
    if (n == 2) return b;
    if (n == 3) return c;

    return findTerm(n - 1, a, b, c)
         + findTerm(n - 2, a, b, c)
         + findTerm(n - 3, a, b, c);
}

int main() {
    int n;
    long long a, b, c;

    scanf("%d", &n);
    scanf("%lld %lld %lld", &a, &b, &c);

    printf("%lld", findTerm(n, a, b, c));

    return 0;
}

