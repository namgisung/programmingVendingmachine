#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "vending.h"

void login_check(struct User user[], struct Can can[], struct Coin coin[]);
void admin_menu(struct User user[], struct Can can[], struct Coin coin[]);
void initialize_info(struct User user[], struct Can can[], struct Coin coin[]);
void display_info(struct User user[], struct Can can[], struct Coin coin[]);
void display_history(void);
void input_can(struct Can can[]);
void input_coin(struct Coin coin[]);
void user_menu(struct User user[], struct Can can[], struct Coin coin[]);
void write_log(const char *actor, const char *action,
               const char *item, int quantity);

#endif