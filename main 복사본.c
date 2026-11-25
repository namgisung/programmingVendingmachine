#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define USER_COUNT 2
#define CAN_COUNT 3
#define COIN_COUNT 3

struct User {
    char id[20];
    char password[20];
};

struct Can {
    char name[30];
    int price;
    int stock;
};

struct Coin {
    int price;
    int quantity;
};


int login_check(struct User user[], int size);
int admin_menu(struct User user[], struct Can can[], struct Coin coin[]);
void initialize_info(struct User user[], struct Can can[], struct Coin coin[]);
void display_info(struct User user[], struct Can can[], struct Coin coin[]);
void display_history(void);
void input_can(struct Can can[]);
void input_coin(struct Coin coin[]);

int main(void) {
    FILE *fp;
    struct User user[2];
    struct Can can[10];
    struct Coin coin[10];
    char input_id[20];
    char input_password[20];

    fp = fopen("../src/user_info.txt", "r");

    if (fp == NULL) {
        printf("파일 열기 실패\n");
        return -1;
    }


    for (int i = 0; i < 2; i++) {
        fscanf(fp, " %19[^,], %19s", user[i].id, user[i].password);
    }
    for (int i = 0; i < 2; i++) {
        printf("ID=[%s], PW=[%s]\n", user[i].id, user[i].password);
    }

    fclose(fp);

    initialize_info(user, can, coin);

    int login = login_check(user, 2);

    if (login == 0) {
        printf("관리자 로그인 성공\n");
        admin_menu(user, can, coin);
    }
    else if (login == 1) {
        printf("일반 사용자 로그인 성공\n");
    }
    else {
        printf("로그인 실패\n");
    }
    return 0;
}

int login_check(struct User user[], int size) {
    char input_id[20];
    char input_password[20];

    printf("ID 입력: ");
    scanf("%19s", input_id);

    printf("Password 입력: ");
    scanf("%19s", input_password);

    for (int i = 0; i < size; i++) {
        if (strncmp(input_id, user[i].id, 20) == 0 &&
            strncmp(input_password, user[i].password, 20) == 0) {
            return i;
            }
    }

    return -1;
}

int admin_menu(struct User user[], struct Can can[], struct Coin coin[]) {
    int menu;
    int repeat = 1;

    while (repeat) {
        printf("\n===== 관리자 메뉴 =====\n");
        printf("1. 주요 정보 초기화\n");
        printf("2. 등록 정보 및 총액 표시\n");
        printf("3. 입출고 이력 표시\n");
        printf("4. 음료 입고\n");
        printf("5. 헌금 추가\n");
        printf("6. 관리자 메뉴 종료\n");
        printf("7. 프로그램 종료\n");
        printf("메뉴 선택: ");

        scanf("%d", &menu);

        switch (menu) {
            case 1:
                printf("주요 정보 초기화\n");
                initialize_info(user, can, coin);
                break;

            case 2:
                printf("등록 정보 및 총액 표시\n");
                display_info(user, can, coin);
                break;

            case 3:
                printf("입출고 이력 표시\n");
                display_history();
                break;

            case 4:
                printf("음료 입고\n");
                input_can(can);
                break;

            case 5:
                input_coin(coin);
                break;

            case 6:
                return 0;
                break;

            case 7:
                exit(0);
                break;

            default:
                printf("잘못된 메뉴입니다.\n");
        }
    }
}

void initialize_info(struct User user[], struct Can can[], struct Coin coin[]) {
    FILE *fp;

    fp = fopen("../src/can_info.txt", "r");

    if (fp == NULL) {
        printf("파일 열기 실패\n");
        return;
    }

    for (int i = 0; i < CAN_COUNT; i++) {
        fscanf(fp, " %29[^,], %d, %d",
               can[i].name, &can[i].price, &can[i].stock);
    }

    fclose(fp);

    fp = fopen("../src/coin_info.txt", "r");

    if (fp == NULL) {
        printf("파일 열기 실패\n");
        return;
    }

    for (int i = 0; i < COIN_COUNT; i++) {
        fscanf(fp, "%d, %d",
               &coin[i].price, &coin[i].quantity);
    }

    fclose(fp);

    fp = fopen("../src/trace_log.txt", "a");

    if (fp == NULL) {
        printf("파일 열기 실패\n");
        return;
    }

    fclose(fp);
}

void display_info(struct User user[], struct Can can[], struct Coin coin[]) {
    int can_total = 0;
    int coin_total = 0;

    printf("\n===== 등록된 사용자 정보 =====\n");

    for (int i = 0; i < 2; i++) {
        printf("ID: %s\n", user[i].id);
    }

    printf("\n===== 등록된 음료 정보 =====\n");

    for (int i = 0; i < CAN_COUNT; i++) {
        printf("%s / 가격: %d원 / 재고: %d개\n",
               can[i].name, can[i].price, can[i].stock);

        can_total += can[i].price * can[i].stock;
    }

    printf("등록된 캔음료 총액: %d원\n", can_total);

    printf("\n===== 등록된 현금 정보 =====\n");

    for (int i = 0; i < COIN_COUNT; i++) {
        printf("%d원 / 수량: %d개\n",
               coin[i].price, coin[i].quantity);

        coin_total += coin[i].price * coin[i].quantity;
    }

    printf("등록된 현금 총액: %d원\n", coin_total);
}

void display_history(void) {
    FILE *fp;
    char buffer[256];
    int count = 0;

    fp = fopen("../src/trace_log.txt", "r");

    if (fp == NULL) {
        printf("파일 열기 실패\n");
        return;
    }

    printf("\n===== 입출고 이력 =====\n");

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
        count++;
    }

    if (count == 0) {
        printf("등록된 이력이 없습니다.\n");
    }

    fclose(fp);
}

void input_can(struct Can can[]) {
    int choice,quantity;
    FILE *fp;

    printf("\n===== 음료 입고 =====\n");

    for (int i = 0; i < CAN_COUNT; i++) {
        printf("%d. %s (가격: %d원, 재고: %d개)\n",
               i + 1, can[i].name, can[i].price, can[i].stock);
    }

    printf("음료 번호: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > CAN_COUNT) {
        printf("잘못된 음료 번호\n");
        return;
    }

    printf("입고 수량: ");
    scanf("%d", &quantity);

    if (quantity <= 0) {
        printf("올바른 수량을 입력하세요.\n");
        return;
    }

    can[choice - 1].stock += quantity;

    fp = fopen("../src/trace_log.txt", "a");

    if (fp == NULL) {
        printf("파일 열기 실패\n");
        return;
    }

    fprintf(fp, "admin, input, %s, %d\n",
            can[choice - 1].name, quantity);

    fclose(fp);

    printf("%s %d개 입고 완료\n",
           can[choice - 1].name, quantity);

}

void input_coin(struct Coin coin[]) {
    int choice,quantity;
    FILE *fp;
    printf("\n===== 현금 추가 =====\n");

    for (int i = 0; i < COIN_COUNT; i++) {
        printf("%d. %d (수량: %d개)\n",
               i + 1, coin[i].price, coin[i].quantity);
    }

    printf("추가할 현금 번호: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > COIN_COUNT) {
        printf("잘못된 음료 번호\n");
        return;
    }

    printf("입고 수량: ");
    scanf("%d", &quantity);

    if (quantity <= 0) {
        printf("올바른 수량을 입력하세요.\n");
        return;
    }

    coin[choice - 1].quantity += quantity;

    fp = fopen("../src/trace_log.txt", "a");

    if (fp == NULL) {
        printf("파일 열기 실패\n");
        return;
    }

    fprintf(fp, "admin, input, %d, %d\n",
            coin[choice - 1].price, quantity);

    fclose(fp);

    printf("%d원 %d개 추가 완료\n",
           coin[choice - 1].price, quantity);


}