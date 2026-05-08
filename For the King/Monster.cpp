#include "Monster.h"
#include <iostream>
#include <cstdlib>

using namespace std;

Monster::Monster(string name, int hp) {
    this->name = name;
    this->hp = hp;
    this->maxHP = hp;
    this->block = 0;
    this->strength = 0;
    this->vulnerable = 0;
    this->burn = 0;
    this->damaged = 0;
    this->intent = INTENT_ATTACK;
}

Monster::~Monster() {
}

string Monster::getName() const {
    return name;
}

int Monster::getHP() const {
    return hp;
}

int Monster::getBlock() const {
    return block;
}

int Monster::getVulnerable() const {
    return vulnerable;
}

int Monster::getBurn() const {
    return burn;
}

int Monster::getDamaged() const {
    return damaged;
}

bool Monster::isDead() const {
    return hp <= 0;
}

void Monster::takeDamage(int damage) {
    if (vulnerable > 0) {
        damage = damage + damage / 2;
    }

    int remainDamage = damage - block;

    if (remainDamage < 0) {
        block -= damage;
        remainDamage = 0;
    }
    else {
        block = 0;
    }

    hp -= remainDamage;

    if (hp < 0) {
        hp = 0;
    }

    cout << name << "이(가) " << remainDamage << " 피해를 받았습니다.\n";
}

void Monster::addBlock(int amount) {
    int realBlock = amount;

    if (damaged > 0) {
        realBlock = amount / 2;
        cout << name << "은(는) 손상 상태라 방어 획득량이 절반으로 감소했습니다.\n";
    }

    block += realBlock;
    cout << name << "이(가) 방어 " << realBlock << "을 얻었습니다.\n";
}

void Monster::addVulnerable(int turn) {
    vulnerable += turn;
    cout << name << "이(가) 취약 " << turn << "을 얻었습니다.\n";
}

void Monster::addBurn(int amount) {
    burn += amount;

    if (burn > 99) {
        burn = 99;
    }

    cout << name << "이(가) 화상 " << amount << "을 얻었습니다. 현재 화상: " << burn << "\n";
}

void Monster::applyBurnDamage() {
    if (burn <= 0) {
        return;
    }

    cout << name << "이(가) 화상으로 " << burn << " 피해를 받았습니다.\n";

    hp -= burn;

    if (hp < 0) {
        hp = 0;
    }

    burn--;

    cout << "화상 수치가 1 감소했습니다. 현재 화상: " << burn << "\n";
}

void Monster::addDamaged(int turn) {
    damaged += turn;
    cout << name << "이(가) 손상 " << turn << "을 얻었습니다. 현재 손상: " << damaged << "\n";
}

void Monster::onTurnStart() {
    block = 0;

    if (vulnerable > 0) {
        vulnerable--;
    }

    if (damaged > 0) {
        damaged--;
    }
}

void Monster::onDeath(Player& player) {
}

JawWorm::JawWorm() : Monster("턱벌레", 30) {
}

void JawWorm::decideIntent() {
    int pattern = rand() % 3;

    if (pattern == 0) {
        intent = INTENT_ATTACK;
    }
    else if (pattern == 1) {
        intent = INTENT_BLOCK;
    }
    else {
        intent = INTENT_BUFF;
    }
}

void JawWorm::showIntent() const {
    cout << "적 행동 예고: ";

    if (intent == INTENT_ATTACK) {
        cout << "공격 - " << 7 + strength << " 피해\n";
    }
    else if (intent == INTENT_BLOCK) {
        cout << "수비 - 방어 10\n";
    }
    else if (intent == INTENT_BUFF) {
        cout << "강화 - 공격 피해 +3\n";
    }
}

void JawWorm::executeIntent(Player& player) {
    if (intent == INTENT_ATTACK) {
        int damage = 7 + strength;
        cout << "턱벌레가 공격합니다. 피해: " << damage << "\n";
        player.takeDamage(damage);
    }
    else if (intent == INTENT_BLOCK) {
        cout << "턱벌레가 수비합니다.\n";
        addBlock(10);
    }
    else if (intent == INTENT_BUFF) {
        strength += 3;
        cout << "턱벌레가 강화합니다. 공격력이 3 증가했습니다.\n";
    }
}

BallBug::BallBug() : Monster("공벌레", 16) {
    curlUsed = false;
}

void BallBug::takeDamage(int damage) {
    if (!curlUsed) {
        curlUsed = true;
        block += 10;
        cout << "공벌레의 공말기 발동! 방어 10을 얻었습니다.\n";
    }

    Monster::takeDamage(damage);
}

void BallBug::decideIntent() {
    int pattern = rand() % 3;

    if (pattern == 0) {
        intent = INTENT_ATTACK;
    }
    else if (pattern == 1) {
        intent = INTENT_BLOCK;
    }
    else {
        intent = INTENT_DEBUFF;
    }
}

void BallBug::showIntent() const {
    cout << "적 행동 예고: ";

    if (intent == INTENT_ATTACK) {
        cout << "공격 - 6 피해\n";
    }
    else if (intent == INTENT_BLOCK) {
        cout << "수비 - 방어 6\n";
    }
    else if (intent == INTENT_DEBUFF) {
        cout << "실뿜기 - 약화 1 부여\n";
    }
}

void BallBug::executeIntent(Player& player) {
    if (intent == INTENT_ATTACK) {
        cout << "공벌레가 공격합니다. 피해: 6\n";
        player.takeDamage(6);
    }
    else if (intent == INTENT_BLOCK) {
        cout << "공벌레가 수비합니다.\n";
        addBlock(6);
    }
    else if (intent == INTENT_DEBUFF) {
        cout << "공벌레가 실뿜기를 사용합니다.\n";
        player.addWeak(1);
    }
}

SporeFungus::SporeFungus() : Monster("버섯포자", 24) {
    growth = 0;
}

void SporeFungus::onTurnStart() {
    Monster::onTurnStart();

    growth += 2;
    cout << "버섯포자의 성장 스텟이 2 증가했습니다. 현재 성장: " << growth << "\n";
}

void SporeFungus::decideIntent() {
    int pattern = rand() % 2;

    if (pattern == 0) {
        intent = INTENT_ATTACK;
    }
    else {
        intent = INTENT_BLOCK;
    }
}

void SporeFungus::showIntent() const {
    cout << "적 행동 예고: ";

    if (intent == INTENT_ATTACK) {
        cout << "공격 - 5 피해, 취약 1 부여\n";
    }
    else if (intent == INTENT_BLOCK) {
        cout << "수비 - 방어 5\n";
    }
}

void SporeFungus::executeIntent(Player& player) {
    if (intent == INTENT_ATTACK) {
        cout << "버섯포자가 공격합니다. 피해: 5, 취약 1 부여\n";
        player.takeDamage(5);
        player.addVulnerable(1);
    }
    else if (intent == INTENT_BLOCK) {
        cout << "버섯포자가 수비합니다.\n";
        addBlock(5);
    }
}

void SporeFungus::onDeath(Player& player) {
    if (growth > 0) {
        cout << "버섯포자가 죽으며 자폭합니다. 피해: " << growth << "\n";
        player.takeDamage(growth);
    }
}