#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define NUM_PLAY 5

// Cau truc cau hoi
struct Question {
    char question[200];
    char optionA[100];
    char optionB[100];
    char optionC[100];
    char optionD[100];
    char correctAnswer;
};

int main() {
    struct Question quiz[MAX_QUESTIONS] = {
        {"1 + 1 = ?", "A. 1", "B. 2", "C. 3", "D. 4", 'B'},
        {"Thu do Viet Nam la gi?", "A. Da Nang", "B. Hue", "C. Ha Noi", "D. Sai Gon", 'C'},
        {"Ngon ngu lap trinh nao duoc dung trong he thong Unix?", "A. Python", "B. C", "C. Java", "D. Pascal", 'B'},
        {"2^3 = ?", "A. 6", "B. 7", "C. 8", "D. 9", 'C'},
        {"Tac gia cua Truyen Kieu la ai?", "A. Ho Xuan Huong", "B. Nguyen Du", "C. Nguyen Dinh Chieu", "D. To Huu", 'B'},
        {"Trong C, ham nao dung de doc file?", "A. printf", "B. scanf", "C. fopen", "D. fgets", 'C'},
        {"So nguyen to dau tien la gi?", "A. 0", "B. 1", "C. 2", "D. 3", 'C'},
        {"Ten goi chinh thuc cua CPU la gi?", "A. Mainboard", "B. Central Processing Unit", "C. Random Access Memory", "D. Graphics Card", 'B'},
        {"Trong C, ky tu ket thuc chuoi la gi?", "A. \\0", "B. \\n", "C. space", "D. /0", 'A'},
        {"Loai bien nao luu gia tri dung/sai?", "A. int", "B. bool", "C. float", "D. char", 'B'}
    };

    char name[50];
    int used[MAX_QUESTIONS] = {0};
    int score = 0;

    printf("=== CHAO MUNG DEN VOI TRO CHOI QUIZ GAME ===\n");
    printf("Nhap ten nguoi choi: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; // xoa dau xuong dong

    srand(time(NULL));

    printf("\nBat dau choi!\n");

    for (int i = 0; i < NUM_PLAY; i++) {
        int index;
        do {
            index = rand() % MAX_QUESTIONS;
        } while (used[index]);
        used[index] = 1;

        printf("\nCau %d: %s\n", i + 1, quiz[index].question);
        printf("%s\n%s\n%s\n%s\n", quiz[index].optionA, quiz[index].optionB, quiz[index].optionC, quiz[index].optionD);
        printf("Nhap dap an (A/B/C/D): ");

        char ans;
        scanf(" %c", &ans);

        if (ans == quiz[index].correctAnswer) {
            printf("Dung roi!\n");
            score++;
        } else {
            printf("Sai roi. Dap an dung la %c.\n", quiz[index].correctAnswer);
        }
    }

    printf("\n=== KET QUA ===\n");
    printf("Nguoi choi: %s\n", name);
    printf("Diem cua ban: %d / %d\n", score, NUM_PLAY);

    // Luu vao file
    FILE *f = fopen("bang_xep_hang.txt", "a");
    if (f != NULL) {
        fprintf(f, "%s %d\n", name, score);
        fclose(f);
    }

    printf("\n=== BANG XEP HANG ===\n");
    f = fopen("bang_xep_hang.txt", "r");
    if (f != NULL) {
        char line[100];
        while (fgets(line, sizeof(line), f)) {
            printf("%s", line);
        }
        fclose(f);
    } else {
        printf("Khong mo duoc file bang_xep_hang.txt\n");
    }

    printf("\nCam on ban da choi!\n");
    return 0;
}
