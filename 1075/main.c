#include <stdio.h>

int main() {
    int N, F;

    scanf("%d %d", &N, &F);

    printf("%2d\n", (F - (N - (N % 100)) % F) % F);

    return 0;
}