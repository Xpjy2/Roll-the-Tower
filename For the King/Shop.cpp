#include "Shop.h"
#include <iostream>
#include <string>

using namespace std;

Shop::Shop() {
    weaponName[0] = "화염도끼";
    weaponName[1] = "냉기창";
    weaponPrice = 100;

    armorName = "사슬갑옷";
    armorPrice = 80;

    potionName = "체력회복 포션";
    potionPrice = 30;
}

void Shop::open(int& playerGold, Player& player) {
    while (true) {
        system("cls");

        cout << "========= 상점 =========\n";
        cout << "보유 골드: " << playerGold << " G\n";
        cout << "현재 무기: " << player.getWeaponName() << "\n\n";

        cout << "1. 무기 - " << weaponPrice << " G\n";
        cout << "2. 방어구 - " << armorName << " / " << armorPrice << " G\n";
        cout << "3. 포션 - " << potionName << " / " << potionPrice << " G\n";
        cout << "0. 나가기\n";

        cout << "\n선택: ";

        string input;
        cin >> input;

        if (input == "q" || input == "Q") {
            cout << "\n상점 안에서는 Q로 게임을 종료할 수 없습니다.\n";
            cout << "상점을 나가려면 0번을 입력하세요.\n";
            system("pause");
            continue;
        }

        if (input == "0") {
            cout << "\n상점을 나갑니다.\n";
            system("pause");
            break;
        }
        else if (input == "1") {
            openWeaponShop(playerGold, player);
        }
        else if (input == "2") {
            buyArmor(playerGold, player);
        }
        else if (input == "3") {
            buyPotion(playerGold, player);
        }
        else {
            cout << "\n잘못된 선택입니다.\n";
            cout << "0, 1, 2, 3 중 하나만 입력하세요.\n";
            system("pause");
        }
    }
}

void Shop::openWeaponShop(int& playerGold, Player& player) {
    while (true) {
        system("cls");

        cout << "========= 무기 상점 =========\n";
        cout << "보유 골드: " << playerGold << " G\n";
        cout << "현재 무기: " << player.getWeaponName() << "\n\n";

        cout << "1. " << weaponName[0] << " - " << weaponPrice << " G\n";
        cout << "   효과: 타격/강타이 열참/진노로 변경\n";
        cout << "   열참: 피해 8, 화상 3\n";
        cout << "   진노: 힘 3 증가\n\n";

        cout << "2. " << weaponName[1] << " - " << weaponPrice << " G\n";
        cout << "   효과: 타격/강타이 고드름/냉기 보호막으로 변경\n";
        cout << "   고드름: 피해 6, 손상 2\n";
        cout << "   냉기 보호막: 피해 3, 다음 공격피해 최대 5 방어\n\n";

        cout << "0. 뒤로가기\n";
        cout << "\n구매할 무기 선택: ";

        string input;
        cin >> input;

        if (input == "q" || input == "Q") {
            cout << "\n상점 안에서는 Q로 게임을 종료할 수 없습니다.\n";
            cout << "뒤로 가려면 0번을 입력하세요.\n";
            system("pause");
            continue;
        }

        if (input == "0") {
            return;
        }

        if (input != "1" && input != "2") {
            cout << "\n잘못된 선택입니다.\n";
            system("pause");
            continue;
        }

        if (playerGold < weaponPrice) {
            cout << "\n골드가 부족합니다.\n";
            system("pause");
            continue;
        }

        playerGold -= weaponPrice;

        if (input == "1") {
            player.setWeapon(WEAPON_FIRE_AXE);
        }
        else if (input == "2") {
            player.setWeapon(WEAPON_ICE_SPEAR);
        }

        cout << "남은 골드: " << playerGold << " G\n";
        system("pause");
        return;
    }
}

void Shop::buyArmor(int& playerGold, Player& player) {
    if (playerGold < armorPrice) {
        cout << "\n골드가 부족합니다.\n";
        system("pause");
        return;
    }

    if (player.getHasChainArmor()) {
        cout << "\n이미 사슬갑옷을 보유하고 있습니다.\n";
        system("pause");
        return;
    }

    playerGold -= armorPrice;
    player.buyChainArmor();

    cout << "남은 골드: " << playerGold << " G\n";
    system("pause");
}

void Shop::buyPotion(int& playerGold, Player& player) {
    if (playerGold < potionPrice) {
        cout << "\n골드가 부족합니다.\n";
        system("pause");
        return;
    }

    playerGold -= potionPrice;
    player.addPotion(1);

    cout << "남은 골드: " << playerGold << " G\n";
    system("pause");
}