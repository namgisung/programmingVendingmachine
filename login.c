#include <stdio.h>
#include <string.h>
#include "functions.h"

void login_check(struct User user[], struct Can can[], struct Coin coin[]) {
    char input_id[20];
    char input_password[20];
    int login = -1;

    printf("ID 입력: ");
    int result = scanf("%19s", input_id);
    if (result != 1)
        return;

    printf("Password 입력: ");
    result = scanf("%19s", input_password);
    if (result != 1)
        return;

    for (int i = 0; i < USER_COUNT; i++) {
        if (strncmp(input_id, user[i].id, 20) == 0 &&
            strncmp(input_password, user[i].password, 20) == 0) {
            login = i;
            }
    }

    if (login == 0) {
        printf("관리자 로그인 성공\n");
        admin_menu(user, can, coin);
    }
    else if (login == 1) {
        printf("일반 사용자 로그인 성공\n");
        user_menu(user, can, coin);
    }
    else {
        printf("로그인 실패\n");
    }

    return;
}