#include <stdio.h>
char str_buffer[2048];
char str_top = 0;

char* str_malloc(int size) {
    char* s = &str_buffer[str_top];
    str_top += size+1;
    s[0] = '\000';
    return s;
}

int str_length(char* s) { 
    int n = 0;
    while (s[n] != '\000') {
        n += 1;
    }
    return n;
}

int str_compar(char* str1, char* str2) {
    int i = 0;
    while (*str1 != '\000' && *str2 != '\000' && *str1 == *str2) {
        str1 += 1;
        str2 += 1;
    }
    
    if (*str1 < *str2) return -1;
    if (*str1 == *str2) return 0;
    return 1;
}

char* str_eolncp(char* s) {
    int n = str_length(s);
    char* t = str_malloc(n-1);
    int i = 0;
    while (i < n-1) {
        t[i] = s[i];
        i += 1;
    }
    t[i] = '\000';
    return t;
}

char* str_concat(char* s1, char* s2) {
    int l1 = str_length(s1);
    int l2 = str_length(s2);
    
    char* s = str_malloc(l1+l2);
    int i = 0;
    while (i < l1) {
        s[i] = s1[i];
        i += 1;
    }
    while (i < l1+l2) {
        s[i] = s2[i-l1];
        i += 1;
    }
    s[l1+l2] = '\000';
    
    return s;
}

char* str_repeat(int n, char* s) {
    int m = str_length(s);
    
    char* t = str_malloc(m*n);
    int i = 0;
    while (i < n) {
        int j = 0;
        while (j < m) {
            t[i*m+j] = s[j];
            j += 1;
        }
        i += 1;
    }
    t[m*n] = '\000';
    
    return t;
}

int str_to_int(char* s) {
    
    int n = 0;
    while (s[n] != '\000') {
        if (n > 0 || s[n] != '-') {
            if (s[n] < '0' || s[n] > '9') {
                return 0;
            }
        }
        n += 1;
    }
    if (n == 0) return 0;
    
    int sign = 1;
    int i = 0;

    if (s[0] == '-') {
        sign = -1;
        i += 1;
    }

    int v = 0;
    while (i < n) {
        v = v*10 + (s[i] - '0');
        i += 1;
    }
    
    return sign * v;
}

char* int_to_str(int v) {
    int sign = 0;
    if (v < 0) {
        v = -v;
        sign = 1;
    }
    int n = 0;
    int u = v;
    while (u >= 10) {
        u = u / 10;
        n += 1;
    }
    n += 1;
    char* s = str_malloc(n + sign);
    s[n + sign] = '\000';
    int i = n + sign - 1;
    u = v;
    do {
        s[i] = '0' + u % 10;
        u = u / 10;
        i -= 1;
    } while (i >= sign);
    if (sign) {
        s[0] = '-';
    }
    return s;
}

int main() {
    printf("%d\n",str_to_int(int_to_str(42)));
    printf("%s\n",int_to_str(str_to_int("42")));
    printf("%d\n",str_to_int(int_to_str(-42)));
    printf("%s\n",int_to_str(str_to_int("-42")));
    printf("%s\n",int_to_str(4));
    printf("%s\n",int_to_str(-4));
}
