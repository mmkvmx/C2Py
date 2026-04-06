from dataclasses import dataclass

@dataclass
class Student:
    grade: int = 0
    age: int = 0

def check_grade(g):
    if g >= 1:
        if g <= 10:
            return 1
        else:
            return 0
    else:
        return 0

def main():
    s = Student()
    s.grade = 0
    s.age = 20
    count = 0
    total = 0
    highest = 0
    lowest = 11
    running = 1
    while running == 1:
        print("1=add 2=stats 3=exit")
        choice = read_int()
        if choice == 1:
            if count < 10:
                print("Enter grade: ", end="")
                g = read_int()
                ok = check_grade(g)
                if ok == 1:
                    total = total + g
                    count = count + 1
                    if g > highest:
                        highest = g
                    if g < lowest:
                        lowest = g
                    print("Added!")
                else:
                    print("Bad grade")
            else:
                print("Full")
        else:
            if choice == 2:
                if count == 0:
                    print("Empty")
                else:
                    avg = int(total / count)
                    print("Count: %d" % (count))
                    print("Avg: %d" % (avg))
                    print("Best: %d" % (highest))
                    print("Worst: %d" % (lowest))
            else:
                if choice == 3:
                    print("Bye")
                    running = 0
                else:
                    print("Unknown")
    return 0

def read_int():
    try:
        return int(input())
    except:
        return -1


if __name__ == "__main__":
    main()
