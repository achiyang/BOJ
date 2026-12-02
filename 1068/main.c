#include <stdio.h>

int N, deleted;
int parent[50];

int count_leaf(int node) {
    if (node == deleted) {
        return 0;
    }

    int ret = 0;

    for (int i = 0; i < N; i++) {
        if (node == parent[i]) {
            ret += count_leaf(i);
        }
    }

    return ret ? ret : 1;
}

int main() {
    int root;

    scanf("%d", &N);

    for (int i = 0; i < N; i++) {
        scanf("%d", &parent[i]);
        if (parent[i] == -1) {
            root = i;
        }
    }

    scanf("%d", &deleted);

    printf("%d\n", count_leaf(root));

    return 0;
}