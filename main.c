#include <stdio.h>
#include <stdlib.h>
#include "functions.h"

int main(void) {
    FILE *fp;
    struct User user[USER_COUNT];
    struct Can can[CAN_COUNT];
    struct Coin coin[COIN_COUNT];

    fp = fopen("../src/user_info.txt", "r");

    if (fp == NULL) {
        printf("파일 열기 실패\n");
        return -1;
    }

    for (int i = 0; i < USER_COUNT; i++) {
        fscanf(fp, " %19[^,], %19s", user[i].id, user[i].password);
    }

    fclose(fp);

    initialize_info(user, can, coin);

    while (1) {
        login_check(user, can, coin);
    }

    return 0;
}