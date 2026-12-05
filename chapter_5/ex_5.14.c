#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXLINES 5000
#define MAXLEN 1000
#define ALLOCSIZE 10000

static char allocbuf[ALLOCSIZE];
static char *allocp = allocbuf;

char *lineptr[MAXLINES];
char *reverseptr[MAXLINES];


int readlines(char *lineptr[], int nlines);
void writelines(char *lineptr[], int nlines);

void my_qsort(void *lineptr[], int left, int right, int (*comp)(const void *, const void *));
int numcmp(const char *, const char *);
void swap(void *v[], int, int);

int my_getline(char *, int);
char *alloc(int);
void afree(char*);


int main (int argc, char *argv[]){
    int nlines;
    int numeric = 0, reverse = 0, c;

    while (--argc > 0 && (*++argv)[0] == '-') {
        while (c = *++argv[0]) {
            switch (c) {
                case 'n':
                    numeric = 1;
                    break;
                case 'r':
                    reverse = 1;
                    break;
                default:
                    printf("find: illegal option %c\n", c);
                    argc = 0;
                    break;
            }
        }
    }
    if ((nlines = readlines(lineptr, MAXLINES)) >= 0){
        my_qsort((void**) lineptr, 0, nlines - 1, (int (*)(const void*, const void*))(numeric ? numcmp : strcmp));
        if (reverse) {
            for (int i = 0; i < nlines / 2; i++) {
                swap((void**)lineptr, i, nlines - 1 - i);
            }
        }
        writelines(lineptr, nlines);
        return 0;
    } else {
        printf("input too big to sort\n");
        return 1;
    }
}

void my_qsort(void *v[], int left, int right, int (*comp)(const void *, const void *)){

    int i, last;


    if(left >= right){
        return;
    }
    swap(v, left, (left + right)/2);
    last = left;
    for (i = left + 1; i <= right; i++){
        if ((*comp)(v[i], v[left]) < 0){
            swap(v, ++last, i);
        }
    }
    swap(v, left, last);
    my_qsort(v, left, last - 1, comp);
    my_qsort(v, last + 1, right, comp);
}

int numcmp(const char *s1, const char *s2){
    double v1, v2;

    v1 = atof(s1);
    v2 = atof(s2);
    if (v1 < v2){
        return -1;
    } else if (v1 > v2){
        return 1;
    } else {
        return 0;
    }
}

void swap(void *v[], int i, int j){
    void *temp;

    temp = v[i];
    v[i] = v[j];
    v[j] = temp;
}

int readlines(char *lineptr[], int maxlines){
    int len, nlines;
    char *p, line[MAXLEN];

    nlines = 0;
    while((len = my_getline(line, MAXLEN)) > 0){
        if (nlines >= maxlines || (p = alloc(len)) == NULL){
            return -1;
        } else {
            line[len - 1] = '\0';
            strcpy(p, line);
            lineptr[nlines++] = p;
        }
    }
    afree(p);

    return nlines;
}

void writelines(char *lineptr[], int nlines){
    int i;

    for (i = 0; i < nlines; i++){
        printf("%s\n", lineptr[i]);
        afree(lineptr[i]);
    }
}

int my_getline(char* s, int lim){
    int c;
    char *start = s;

    while (--lim > 0 && (c = getchar()) != EOF && c != '\n'){
        *s++ = c;
    }
    if (c == '\n'){
        *s++ = c;
    }
    *s = '\0';
    return (s - start);
}

char *alloc(int n){
    if (allocbuf + ALLOCSIZE - allocp >= n){
        allocp += n;
        return allocp - n;
    } else {
        return 0;
    }
}

void afree(char *ptr) {
    if (ptr >= allocbuf && ptr < allocbuf + ALLOCSIZE) {
        allocp = ptr;
    }
}
