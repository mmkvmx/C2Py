#include <stdio.h>

struct Student {
    int age;
    int grade;
    float score;
};

int average(int a, int b) {
    int result = (a + b) / 2;
    return result;
}

int main() {
    struct Student s;
    s.age = 20;
    s.grade = 3;
    s.score = 95;

    printf("Age: %d\n", s.age);
    printf("Grade: %d\n", s.grade);
    printf("Score: %d\n", s.score);

    int avg = average(s.age, s.grade);
    printf("Avg: %d\n", avg);

    if (s.score >= 90) {
        printf("Excellent!\n");
    } else {
        printf("Not excellent\n");
    }

    int i = 0;
    while (i < s.grade) {
        printf("Step: %d\n", i);
        i = i + 1;
    }

    if (s.age >= 18) {
        printf("Adult\n");
    } else {
        printf("Minor\n");
    }

    return 0;
}