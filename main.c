#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LEN 60
#define SUBJECT_COUNT 4
#define DATA_FILE "data/students.txt"

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int credits[SUBJECT_COUNT];
    float scores[SUBJECT_COUNT]; /* 0 - 100 оноо */
    float gpa;                   /* 0.0 - 4.0 голч */
} Student;

/* Функцийн прототипууд */
void clearInputBuffer(void);
int readIntSafe(const char *prompt, int minVal, int maxVal);
float readFloatSafe(const char *prompt, float minVal, float maxVal);
void readLineSafe(const char *prompt, char *buffer, int size);

float scoreToGradePoint(float score);
float sumScoresRecursive(const float scores[], int index, int n);
float calculateGpa(const Student *s);

void addStudent(Student *list, int *count);
void printTranscript(const Student *s);
void listAllStudents(const Student *list, int count);
void searchStudentById(const Student *list, int count);
void searchStudentByName(const Student *list, int count);
void sortStudentsByGpa(Student *list, int count, int descending);

void loadFromFile(Student *list, int *count, const char *filename);
void saveToFile(const Student *list, int count, const char *filename);
void printMenu(void);

int main(void) {
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice;
    int running = 1;

    loadFromFile(students, &count, DATA_FILE);

    while (running) {
        printMenu();
        choice = readIntSafe("Сонголт (0-6): ", 0, 6);

        switch (choice) {
            case 1:
                addStudent(students, &count);
                break;
            case 2:
                listAllStudents(students, count);
                break;
            case 3:
                searchStudentById(students, count);
                break;
            case 4:
                searchStudentByName(students, count);
                break;
            case 5:
                sortStudentsByGpa(students, count, 1);
                break;
            case 6: {
                int id = readIntSafe("Дүнгийн хуудас хэвлэх оюутны ID: ", 1, 999999);
                int found = 0;
                for (int i = 0; i < count; i++) {
                    if (students[i].id == id) {
                        printTranscript(&students[i]);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("ID=%d дугаартай оюутан олдсонгүй.\n", id);
                }
                break;
            }
            case 0:
                saveToFile(students, count, DATA_FILE);
                printf("Өгөгдөл хадгалагдлаа. Программаас гарлаа.\n");
                running = 0;
                break;
            default:
                printf("Буруу сонголт.\n");
                break;
        }
    }

    return 0;
}

/* Оролтын буферт үлдсэн тэмдэгтүүдийг цэвэрлэх */
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* хоосон давталт */
    }
}

/* Бүхэл тоог аюулгүй унших (буруу оролтод унахгүй) */
int readIntSafe(const char *prompt, int minVal, int maxVal) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            clearInputBuffer();
            if (value >= minVal && value <= maxVal) {
                return value;
            }
            printf("Утга [%d .. %d] хооронд байх ёстой.\n", minVal, maxVal);
        } else {
            printf("Зөвхөн бүхэл тоо оруулна уу!\n");
            clearInputBuffer();
        }
    }
}

/* Бутархай тоог аюулгүй унших */
float readFloatSafe(const char *prompt, float minVal, float maxVal) {
    float value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%f", &value) == 1) {
            clearInputBuffer();
            if (value >= minVal && value <= maxVal) {
                return value;
            }
            printf("Утга [%.1f .. %.1f] хооронд байх ёстой.\n", minVal, maxVal);
        } else {
            printf("Зөвхөн тоон утга оруулна уу!\n");
            clearInputBuffer();
        }
    }
}

/* Мөр унших ба шинэ мөрийн тэмдэгтийг арилгах */
void readLineSafe(const char *prompt, char *buffer, int size) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, size, stdin) != NULL) {
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len - 1] == '\n') {
                buffer[len - 1] = '\0';
            } else {
                clearInputBuffer();
            }
            if (strlen(buffer) > 0) {
                return;
            }
        } else {
            clearInputBuffer();
        }
        printf("Хоосон утга байж болохгүй, дахин оруулна уу.\n");
    }
}

/* 100 оноог 4.0 голч оноонд шилжүүлэх */
float scoreToGradePoint(float score) {
    if (score >= 90.0f) return 4.0f;
    if (score >= 85.0f) return 3.7f;
    if (score >= 80.0f) return 3.3f;
    if (score >= 75.0f) return 3.0f;
    if (score >= 70.0f) return 2.7f;
    if (score >= 65.0f) return 2.3f;
    if (score >= 60.0f) return 2.0f;
    return 0.0f;
}

/* Рекурсив функц: хичээлийн оноонуудын нийлбэрийг бодох */
float sumScoresRecursive(const float scores[], int index, int n) {
    if (index >= n) {
        return 0.0f; /* Суурь нөхцөл */
    }
    return scores[index] + sumScoresRecursive(scores, index + 1, n);
}

/* Кредитэд суурилсан голч дүн (GPA) бодох */
float calculateGpa(const Student *s) {
    float weightedSum = 0.0f;
    int totalCredits = 0;

    for (int i = 0; i < SUBJECT_COUNT; i++) {
        float gp = scoreToGradePoint(s->scores[i]);
        weightedSum += gp * (float)s->credits[i];
        totalCredits += s->credits[i];
    }

    if (totalCredits == 0) {
        return 0.0f;
    }
    return weightedSum / (float)totalCredits;
}

/* Шинэ оюутан нэмэх (массив болон тоолуурыг заагчаар өөрчилнө) */
void addStudent(Student *list, int *count) {
    if (*count >= MAX_STUDENTS) {
        printf("Оюутны дээд хязгаар (%d) дүүрсэн байна.\n", MAX_STUDENTS);
        return;
    }

    Student s;
    int duplicate;
    do {
        duplicate = 0;
        s.id = readIntSafe("Оюутны ID (бүхэл тоо): ", 1, 999999);
        for (int i = 0; i < *count; i++) {
            if (list[i].id == s.id) {
                printf("Энэ ID аль хэдийн бүртгэгдсэн байна. Өөр ID оруулна уу.\n");
                duplicate = 1;
                break;
            }
        }
    } while (duplicate);

    char tempName[MAX_NAME_LEN];
    readLineSafe("Оюутны нэр: ", tempName, MAX_NAME_LEN);
    strcpy(s.name, tempName);

    for (int i = 0; i < SUBJECT_COUNT; i++) {
        char promptBuf[80];
        snprintf(promptBuf, sizeof(promptBuf), "  Хичээл #%d кредит (1-6): ", i + 1);
        s.credits[i] = readIntSafe(promptBuf, 1, 6);

        snprintf(promptBuf, sizeof(promptBuf), "  Хичээл #%d оноо (0-100): ", i + 1);
        s.scores[i] = readFloatSafe(promptBuf, 0.0f, 100.0f);
    }

    s.gpa = calculateGpa(&s);
    list[*count] = s;
    (*count)++;

    printf("'%s' (ID: %d) оюутан амжилттай нэмэгдлээ. GPA: %.2f\n", s.name, s.id, s.gpa);
}

/* Нэг оюутны дүнгийн хуудас хэвлэх */
void printTranscript(const Student *s) {
    float totalScore = sumScoresRecursive(s->scores, 0, SUBJECT_COUNT);
    float avgScore = totalScore / (float)SUBJECT_COUNT;

    printf("\n================ ДҮНГИЙН ХУУДАС ================\n");
    printf("ID   : %d\n", s->id);
    printf("Нэр  : %s\n", s->name);
    printf("------------------------------------------------\n");
    printf("Хичээл | Кредит | Оноо   | Голч оноо\n");
    for (int i = 0; i < SUBJECT_COUNT; i++) {
        printf("#%-5d | %-6d | %-6.1f | %.2f\n",
               i + 1, s->credits[i], s->scores[i], scoreToGradePoint(s->scores[i]));
    }
    printf("------------------------------------------------\n");
    printf("Онооны нийлбэр (рекурс): %.1f (Дундаж: %.1f)\n", totalScore, avgScore);
    printf("Нийлбэр голч дүн (GPA)  : %.2f / 4.00\n", s->gpa);
    printf("================================================\n\n");
}

/* Бүх оюутны жагсаалт */
void listAllStudents(const Student *list, int count) {
    if (count == 0) {
        printf("Бүртгэлтэй оюутан алга.\n");
        return;
    }

    printf("\n%-6s | %-25s | %s\n", "ID", "Нэр", "GPA");
    printf("-------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-6d | %-25s | %.2f\n", list[i].id, list[i].name, list[i].gpa);
    }
    printf("\n");
}

/* ID-аар хайх */
void searchStudentById(const Student *list, int count) {
    if (count == 0) {
        printf("Хайх өгөгдөл алга.\n");
        return;
    }

    int targetId = readIntSafe("Хайх ID: ", 1, 999999);
    for (int i = 0; i < count; i++) {
        if (list[i].id == targetId) {
            printTranscript(&list[i]);
            return;
        }
    }
    printf("ID=%d оюутан олдсонгүй.\n", targetId);
}

/* Нэрээр хайх (string.h-ийн strstr ба strcmp ашиглана) */
void searchStudentByName(const Student *list, int count) {
    if (count == 0) {
        printf("Хайх өгөгдөл алга.\n");
        return;
    }

    char query[MAX_NAME_LEN];
    readLineSafe("Хайх нэр (эсвэл хэсэг): ", query, MAX_NAME_LEN);

    int foundCount = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].name, query) == 0 || strstr(list[i].name, query) != NULL) {
            printf("Олдсон -> ID: %d | Нэр: %s | GPA: %.2f\n",
                   list[i].id, list[i].name, list[i].gpa);
            foundCount++;
        }
    }

    if (foundCount == 0) {
        printf("'%s' нэртэй оюутан олдсонгүй.\n", query);
    }
}

/* Голч дүн (GPA)-аар эрэмбэлэх (Bubble sort) */
void sortStudentsByGpa(Student *list, int count, int descending) {
    if (count < 2) {
        printf("Эрэмбэлэхэд дор хаяж 2 оюутан шаардлагатай.\n");
        return;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            int swapNeeded = 0;
            if (descending) {
                if (list[j].gpa < list[j + 1].gpa) swapNeeded = 1;
            } else {
                if (list[j].gpa > list[j + 1].gpa) swapNeeded = 1;
            }

            if (swapNeeded) {
                Student temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    printf("Оюутнуудыг GPA-аар амжилттай эрэмбэллээ.\n");
    listAllStudents(list, count);
}

/* Файлаас өгөгдөл ачаалах */
void loadFromFile(Student *list, int *count, const char *filename) {
    FILE *fp = fopen(filename, "r");
    *count = 0;

    if (fp == NULL) {
        printf("'%s' файл олдсонгүй, шинэ өгөгдлөөр эхэлнэ.\n", filename);
        return;
    }

    while (*count < MAX_STUDENTS) {
        Student s;
        int readItems = fscanf(fp, "%d;%59[^;];%d;%d;%d;%d;%f;%f;%f;%f;%f\n",
                               &s.id, s.name,
                               &s.credits[0], &s.credits[1], &s.credits[2], &s.credits[3],
                               &s.scores[0], &s.scores[1], &s.scores[2], &s.scores[3],
                               &s.gpa);
        if (readItems == 11) {
            list[*count] = s;
            (*count)++;
        } else {
            break;
        }
    }

    fclose(fp);
    printf("Файлаас %d оюутны мэдээлэл ачааллаа.\n", *count);
}

/* Файл руу өгөгдөл хадгалах */
void saveToFile(const Student *list, int count, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("'%s' файлыг хадгалахад алдаа гарлаа.\n", filename);
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d;%s;%d;%d;%d;%d;%.2f;%.2f;%.2f;%.2f;%.2f\n",
                list[i].id, list[i].name,
                list[i].credits[0], list[i].credits[1], list[i].credits[2], list[i].credits[3],
                list[i].scores[0], list[i].scores[1], list[i].scores[2], list[i].scores[3],
                list[i].gpa);
    }

    fclose(fp);
}

/* Үндсэн цэс хэвлэх */
void printMenu(void) {
    printf("\n--- ОЮУТНЫ ДҮНГИЙН СИСТЕМ (СЭДЭВ 9) ---\n");
    printf("1. Оюутан нэмэх\n");
    printf("2. Бүх оюутныг харах\n");
    printf("3. ID-аар хайх\n");
    printf("4. Нэрээр хайх\n");
    printf("5. Голч дүн (GPA)-аар эрэмбэлэх\n");
    printf("6. Дүнгийн хуудас хэвлэх\n");
    printf("0. Хадгалаад гарах\n");
}
