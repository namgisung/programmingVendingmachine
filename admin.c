#include <stdio.h>
#include <stdlib.h>
#include "functions.h"

void admin_menu(struct User user[], struct Can can[], struct Coin coin[]) {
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

        int result = scanf("%d", &menu);
        if (result != 1)
            return;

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
                return;
                break;

            case 7:
                exit(0);
                break;

            default:
                printf("잘못된 메뉴입니다.\n");
        }
    }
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

    write_log("admin", "input", can[choice - 1].name, quantity);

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
        printf("잘못된 현금 번호\n");
        return;
    }

    printf("입고 수량: ");
    scanf("%d", &quantity);

    if (quantity <= 0) {
        printf("올바른 수량을 입력하세요.\n");
        return;
    }

    coin[choice - 1].quantity += quantity;

    char price_str[20];

    snprintf(price_str, sizeof(price_str), "%d",
             coin[choice - 1].price);

    write_log("admin", "input", price_str, quantity);

    printf("%d원 %d개 추가 완료\n",
           coin[choice - 1].price, quantity);

}