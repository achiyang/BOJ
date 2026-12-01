#include <stdio.h>
#include <string.h>

#define MAX_DIGITS 3000

typedef struct {
    int digit[MAX_DIGITS];
    int len;
    int sign;
} BigInt;

void init(BigInt *n)
{
    memset(n->digit, 0, sizeof(n->digit));
    n->len = 1;
    n->sign = 1;
}

void normalize(BigInt *n)
{
    while (n->len > 1 && n->digit[n->len - 1] == 0)
        n->len--;

    if (n->len == 1 && n->digit[0] == 0)
        n->sign = 1;
}

int parse(BigInt *n, const char *s)
{
    init(n);

    int start = 0;

    if (s[0] == '-') {
        n->sign = -1;
        start = 1;
    }
    else if (s[0] == '+') {
        start = 1;
    }

    int length = (int)strlen(s) - start;

    if (length <= 0 || length > MAX_DIGITS)
        return 0;

    n->len = length;

    for (int i = 0; i < length; i++) {
        char c = s[start + i];

        if (c < '0' || c > '9')
            return 0;

        n->digit[i] = c - '0';
    }

    for (int i = 0; i < length / 2; i++) {
        int temp = n->digit[i];
        n->digit[i] = n->digit[length - 1 - i];
        n->digit[length - 1 - i] = temp;
    }

    normalize(n);
    return 1;
}

void printBigInt(const BigInt *n)
{
    if (n->sign == -1)
        printf("-");

    for (int i = n->len - 1; i >= 0; i--)
        printf("%d", n->digit[i]);
}

int compareAbs(const BigInt *a, const BigInt *b)
{
    if (a->len > b->len) return 1;
    if (a->len < b->len) return -1;

    for (int i = a->len - 1; i >= 0; i--) {
        if (a->digit[i] > b->digit[i]) return 1;
        if (a->digit[i] < b->digit[i]) return -1;
    }

    return 0;
}

int addAbs(BigInt *r, const BigInt *a, const BigInt *b)
{
    init(r);

    int carry = 0;
    int len = a->len > b->len ? a->len : b->len;

    for (int i = 0; i < len; i++) {
        int sum = carry;

        if (i < a->len) sum += a->digit[i];
        if (i < b->len) sum += b->digit[i];

        r->digit[i] = sum % 10;
        carry = sum / 10;
    }

    r->len = len;

    if (carry) {
        if (r->len >= MAX_DIGITS)
            return 0;

        r->digit[r->len++] = carry;
    }

    return 1;
}

int subAbs(BigInt *r, const BigInt *a, const BigInt *b)
{
    init(r);

    int borrow = 0;

    for (int i = 0; i < a->len; i++) {
        int sub = a->digit[i] - borrow;

        if (i < b->len)
            sub -= b->digit[i];

        if (sub < 0) {
            sub += 10;
            borrow = 1;
        }
        else {
            borrow = 0;
        }

        r->digit[i] = sub;
    }

    r->len = a->len;
    normalize(r);

    return 1;
}

int add(BigInt *r, const BigInt *a, const BigInt *b)
{
    BigInt temp;

    if (a->sign == b->sign) {
        if (!addAbs(&temp, a, b))
            return 0;

        temp.sign = a->sign;
    }
    else {
        int cmp = compareAbs(a, b);

        if (cmp == 0) {
            init(&temp);
        }
        else if (cmp > 0) {
            subAbs(&temp, a, b);
            temp.sign = a->sign;
        }
        else {
            subAbs(&temp, b, a);
            temp.sign = b->sign;
        }
    }

    normalize(&temp);
    *r = temp;

    return 1;
}

int sub(BigInt *r, const BigInt *a, const BigInt *b)
{
    BigInt temp = *b;
    temp.sign *= -1;

    return add(r, a, &temp);
}

int mul(BigInt *r, const BigInt *a, const BigInt *b)
{
    BigInt temp;
    init(&temp);

    if (a->len + b->len > MAX_DIGITS + 1)
        return 0;

    for (int i = 0; i < a->len; i++) {
        int carry = 0;

        for (int j = 0; j < b->len; j++) {
            int pos = i + j;

            int value = temp.digit[pos]
                      + a->digit[i] * b->digit[j]
                      + carry;

            temp.digit[pos] = value % 10;
            carry = value / 10;
        }

        int pos = i + b->len;

        while (carry) {
            if (pos >= MAX_DIGITS)
                return 0;

            int value = temp.digit[pos] + carry;

            temp.digit[pos] = value % 10;
            carry = value / 10;
            pos++;
        }
    }

    temp.len = a->len + b->len;

    if (temp.len > MAX_DIGITS)
        temp.len = MAX_DIGITS;

    temp.sign = a->sign * b->sign;

    normalize(&temp);
    *r = temp;

    return 1;
}

int main(void)
{
    BigInt a, b, result;
    char s1[MAX_DIGITS + 2];
    char s2[MAX_DIGITS + 2];

    scanf("%3001s", s1);
    scanf("%3001s", s2);

    if (!parse(&a, s1) || !parse(&b, s2))
        return 1;

    if (!add(&result, &a, &b))
        return 1;
    printBigInt(&result);
    printf("\n");

    if (!sub(&result, &a, &b))
        return 1;
    printBigInt(&result);
    printf("\n");

    if (!mul(&result, &a, &b))
        return 1;
    printBigInt(&result);
    printf("\n");

    return 0;
}