#include <stdio.h>

struct Student {
    int grade;
    int age;
};

int check_grade(int g) {
    if (g >= 1) {
        if (g <= 10) {
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

int main() {
    struct Student s;
    s.grade = 0;
    s.age = 20;

    int count = 0;
    int total = 0;
    int highest = 0;
    int lowest = 11;
    int running = 1;

    while (running == 1) {
        printf("1=add 2=stats 3=exit\n");
        int choice = read_int();

        if (choice == 1) {
            if (count < 10) {
                printf("Enter grade: ");
                int g = read_int();
                int ok = check_grade(g);
                if (ok == 1) {
                    total = total + g;
                    count = count + 1;
                    if (g > highest) {
                        highest = g;
                    }
                    if (g < lowest) {
                        lowest = g;
                    }
                    printf("Added!\n");
                } else {
                    printf("Bad grade\n");
                }
            } else {
                printf("Full\n");
            }
        } else {
            if (choice == 2) {
                if (count == 0) {
                    printf("Empty\n");
                } else {
                    int avg = total / count;
                    printf("Count: %d\n", count);
                    printf("Avg: %d\n", avg);
                    printf("Best: %d\n", highest);
                    printf("Worst: %d\n", lowest);
                }
            } else {
                if (choice == 3) {
                    printf("Bye\n");
                    running = 0;
                } else {
                    printf("Unknown\n");
                }
            }
        }
    }

    return 0;
}