#ifndef VENDING_H
#define VENDING_H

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

#endif