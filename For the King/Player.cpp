#include "Player.h"
#include <iostream>

using namespace std;

Player::Player() {
    maxHP = 80;
    hp = 80;
    block = 0;
    potionCount = 3;
    vulnerable = 0;
    weak = 0;

    weapon = WEAPON_BASIC;
    strength = 0;
    frostShield = 0;
    hasChainArmor = false;
}

int Player::getHP() const {
    return hp;
}

int Player::getMaxHP() const {
    return maxHP;
}

int Player::getBlock() const {
    return block;
}

int Player::getPotionCount() const {
    return potionCount;
}

int Player::getVulnerable() const {
    return vulnerable;
}

int Player::getWeak() const {
    return weak;
}

WeaponType Player::getWeapon() const {
    return weapon;
}

const char* Player::getWeaponName() const {
    if (weapon == WEAPON_FIRE_AXE) {
        return "화염도끼";
    }
    else if (weapon == WEAPON_ICE_SPEAR) {
        return "냉기창";
    }

    return "기본 무기";
}

int Player::getStrength() const {
    return strength;
}

int Player::getFrostShield() const {
    return frostShield;
}

bool Player::getHasChainArmor() const {
    return hasChainArmor;
}

void Player::setWeapon(WeaponType newWeapon) {
    weapon = newWeapon;

    if (weapon == WEAPON_FIRE_AXE) {
        cout << "화염도끼를 장착했습니다.\n";
        cout << "전투 행동이 [열참 / 진노]로 변경됩니다.\n";
    }
    else if (weapon == WEAPON_ICE_SPEAR) {
        cout << "냉기창을 장착했습니다.\n";
        cout << "전투 행동이 [고드름 / 냉기 보호막]으로 변경됩니다.\n";
    }
    else {
        cout << "기본 무기를 장착했습니다.\n";
    }
}

void Player::buyChainArmor() {
    hasChainArmor = true;
    cout << "사슬갑옷을 구매했습니다. 현재는 장비 데이터만 저장됩니다.\n";
}

void Player::addStrength(int amount) {
    strength += amount;
    cout << "힘이 " << amount << " 증가했습니다. 현재 힘: " << strength << "\n";
}

void Player::addFrostShield(int amount) {
    frostShield = amount;
    cout << "냉기 보호막 " << amount << "을 생성했습니다.\n";
}

void Player::resetBattleBuffs() {
    strength = 0;
    frostShield = 0;
    block = 0;
    vulnerable = 0;
    weak = 0;
}

void Player::addPotion(int amount) {
    potionCount += amount;
    cout << "포션을 " << amount << "개 획득했습니다. 현재 포션: " << potionCount << "\n";
}

void Player::addBlock(int amount) {
    block += amount;
    cout << "플레이어가 방어 " << amount << "을 얻었습니다.\n";
}

void Player::takeDamage(int damage) {
    if (vulnerable > 0) {
        damage = damage + damage / 2;
    }

    int remainDamage = damage;

    if (block > 0) {
        if (block >= remainDamage) {
            block -= remainDamage;
            remainDamage = 0;
        }
        else {
            remainDamage -= block;
            block = 0;
        }
    }

    if (remainDamage > 0 && frostShield > 0) {
        int blockedDamage = frostShield;

        if (blockedDamage > remainDamage) {
            blockedDamage = remainDamage;
        }

        remainDamage -= blockedDamage;

        cout << "냉기 보호막이 피해 " << blockedDamage << "을 막았습니다.\n";

        frostShield = 0;
        cout << "냉기 보호막이 사라졌습니다.\n";
    }

    hp -= remainDamage;

    if (hp < 0) {
        hp = 0;
    }

    cout << "플레이어가 " << remainDamage << " 피해를 받았습니다.\n";
}

void Player::heal(int amount) {
    int beforeHP = hp;

    hp += amount;

    if (hp > maxHP) {
        hp = maxHP;
    }

    cout << "체력을 " << hp - beforeHP << " 회복했습니다. 현재 HP: " << hp << "\n";
}

void Player::usePotion() {
    if (potionCount <= 0) {
        cout << "포션이 없습니다.\n";
        return;
    }

    potionCount--;
    heal(10);
}

int Player::calculateAttackDamage(int baseDamage) const {
    int damage = baseDamage + strength;

    if (weak > 0) {
        damage = damage - damage / 4;
    }

    return damage;
}

void Player::addVulnerable(int turn) {
    vulnerable += turn;
    cout << "플레이어가 취약 " << turn << "을 얻었습니다.\n";
}

void Player::addWeak(int turn) {
    weak += turn;
    cout << "플레이어가 약화 " << turn << "을 얻었습니다.\n";
}

void Player::decreaseDebuffs() {
    if (vulnerable > 0) {
        vulnerable--;
    }

    if (weak > 0) {
        weak--;
    }

    block = 0;
}

bool Player::isDead() const {
    return hp <= 0;
}