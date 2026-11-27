#include <stdio.h>
#include "functions.h"
#include <time.h>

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

void write_log(const char *actor, const char *action,
               const char *item, int quantity) {
    FILE *fp;
    time_t now;
    struct tm *local_time;
    char timestamp[30];

    now = time(NULL);
    local_time = localtime(&now);

    strftime(timestamp, sizeof(timestamp),
             "%Y-%m-%d %H:%M:%S", local_time);

    fp = fopen("../src/trace_log.txt", "a");

    if (fp == NULL) {
        printf("파일 열기 실패\n");
        return;
    }

    fprintf(fp, "[%s] %s, %s, %s, %d\n",
            timestamp, actor, action, item, quantity);

    fclose(fp);
}