#include <stdio.h>
#include "functions.h"

void user_menu(struct User user[], struct Can can[], struct Coin coin[]) {
    int choice, quantity, user_cost, extra, change, answer;
    int total, count[COIN_COUNT], divided_cost[COIN_COUNT];
    int temp_coin[COIN_COUNT];

    printf("\n===== 음료 =====\n");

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

    printf("음료 수량: ");
    scanf("%d", &quantity);

    if (quantity <= 0 || quantity > can[choice - 1].stock) {
        printf("잘못된 음료 수량\n");
        return;
    }

    total = can[choice - 1].price * quantity;

    printf("총 금액: %d원\n", total);
    printf("지불할 돈: ");
    scanf("%d", &user_cost);

    if (user_cost < total) {
        printf("지불한 금액이 부족합니다.\n");
        return;
    }

    change = user_cost - total;

    int divided = user_cost;

    for (int i = 0; i < COIN_COUNT; i++) {
        divided_cost[i] = divided / coin[i].price;
        divided %= coin[i].price;
    }

    
    for (int i = 0; i < COIN_COUNT; i++) {
        temp_coin[i] = coin[i].quantity + divided_cost[i];
        count[i] = 0;
    }


    extra = change;

    for (int i = 0; i < COIN_COUNT; i++) {
        count[i] = extra / coin[i].price;

        if (count[i] > temp_coin[i]) {
            count[i] = temp_coin[i];
        }

        extra -= count[i] * coin[i].price;
    }

    if (extra != 0) {
        printf("거스름돈을 지급할 현금이 부족합니다.\n");
        return;
    }


    can[choice - 1].stock -= quantity;

    for (int i = 0; i < COIN_COUNT; i++) {
        coin[i].quantity = temp_coin[i] - count[i];
    }


    write_log("user", "output", can[choice - 1].name, quantity);

    for (int i = 0; i < COIN_COUNT; i++) {
        if (divided_cost[i] > 0) {
            char price_str[20];
            snprintf(price_str, sizeof(price_str), "%d",
                     coin[i].price);
            write_log("user", "input", price_str, divided_cost[i]);
        }
    }

    for (int i = 0; i < COIN_COUNT; i++) {
        if (count[i] > 0) {
            char price_str[20];
            snprintf(price_str, sizeof(price_str), "%d",
                     coin[i].price);
            write_log("user", "output", price_str, count[i]);
        }
    }

    printf("주문을 계속하실건가용??(y=1.n=0): ");
    scanf(" %d", &answer);

    if (answer == 1) {
        user_menu(user, can, coin);
    }
    else if (answer == 0) {
        return;
    }
}