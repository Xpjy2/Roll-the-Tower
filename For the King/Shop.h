#ifndef SHOP_H
#define SHOP_H

#include <string>
#include "Player.h"

using namespace std;

class Shop {
private:
    string weaponName[2];
    int weaponPrice;

    string armorName;
    int armorPrice;

    string potionName;
    int potionPrice;

public:
    Shop();

    void open(int& playerGold, Player& player);
    void openWeaponShop(int& playerGold, Player& player);
    void buyArmor(int& playerGold, Player& player);
    void buyPotion(int& playerGold, Player& player);
};

#endif