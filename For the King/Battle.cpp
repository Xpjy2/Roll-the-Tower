#include "Battle.h"
#include <iostream>
#include <cstdlib>

using namespace std;

Monster* Battle::createRandomMonster() {
    int type = rand() % 3;

    if (type == 0) {
        return new JawWorm();
    }
    else if (type == 1) {
        return new BallBug();
    }
    else {
        return new SporeFungus();
    }
}

bool Battle::startMonsterBattle(Player& player) {
    Monster* monster = createRandomMonster();

    player.resetBattleBuffs();

    cout << "\n===== 전투 시작 =====\n";
    cout << monster->getName() << " 등장!\n";
    cout << "현재 장착 무기: " << player.getWeaponName() << "\n";

    while (!player.isDead() && !monster->isDead()) {
        monster->onTurnStart();
        monster->applyBurnDamage();

        if (monster->isDead()) {
            cout << monster->getName() << "이(가) 화상 피해로 처치되었습니다!\n";
            monster->onDeath(player);

            delete monster;

            player.resetBattleBuffs();

            if (player.isDead()) {
                return false;
            }

            return true;
        }

        monster->decideIntent();

        cout << "\n===== 전투 상태 =====\n";
        cout << "플레이어 HP: " << player.getHP()
            << " / 방어: " << player.getBlock()
            << " / 포션: " << player.getPotionCount()
            << " / 취약: " << player.getVulnerable()
            << " / 약화: " << player.getWeak()
            << " / 힘: " << player.getStrength()
            << " / 냉기보호막: " << player.getFrostShield() << "\n";

        cout << monster->getName()
            << " HP: " << monster->getHP()
            << " / 방어: " << monster->getBlock()
            << " / 취약: " << monster->getVulnerable()
            << " / 화상: " << monster->getBurn()
            << " / 손상: " << monster->getDamaged() << "\n";

        monster->showIntent();

        cout << "\n행동 선택\n";

        if (player.getWeapon() == WEAPON_FIRE_AXE) {
            cout << "1. 열참 - 피해 8, 화상 3\n";
            cout << "2. 진노 - 힘 3 증가\n";
        }
        else if (player.getWeapon() == WEAPON_ICE_SPEAR) {
            cout << "1. 고드름 - 피해 6, 손상 2\n";
            cout << "2. 냉기 보호막 - 피해 3, 다음 공격피해 최대 5 방어\n";
        }
        else {
            cout << "1. 타격 - 공격 6\n";
            cout << "2. 강타 - 공격 4, 취약 2 부여\n";
        }

        cout << "3. 수비 - 방어 10\n";
        cout << "4. 포션 사용 - HP 10 회복\n";
        cout << "선택: ";

        int choice;
        cin >> choice;

        if (choice == 1) {
            if (player.getWeapon() == WEAPON_FIRE_AXE) {
                int damage = player.calculateAttackDamage(8);
                cout << "열참 사용! 피해: " << damage << "\n";
                monster->takeDamage(damage);

                if (!monster->isDead()) {
                    monster->addBurn(3);
                }
            }
            else if (player.getWeapon() == WEAPON_ICE_SPEAR) {
                int damage = player.calculateAttackDamage(6);
                cout << "고드름 사용! 피해: " << damage << "\n";
                monster->takeDamage(damage);

                if (!monster->isDead()) {
                    monster->addDamaged(2);
                }
            }
            else {
                int damage = player.calculateAttackDamage(6);
                cout << "타격 사용! 피해: " << damage << "\n";
                monster->takeDamage(damage);
            }
        }
        else if (choice == 2) {
            if (player.getWeapon() == WEAPON_FIRE_AXE) {
                cout << "진노 사용!\n";
                player.addStrength(3);
            }
            else if (player.getWeapon() == WEAPON_ICE_SPEAR) {
                int damage = player.calculateAttackDamage(3);
                cout << "냉기 보호막 사용! 피해: " << damage << "\n";
                monster->takeDamage(damage);
                player.addFrostShield(5);
            }
            else {
                int damage = player.calculateAttackDamage(4);
                cout << "강타 사용! 피해: " << damage << "\n";
                monster->takeDamage(damage);

                if (!monster->isDead()) {
                    monster->addVulnerable(2);
                }
            }
        }
        else if (choice == 3) {
            player.addBlock(10);
        }
        else if (choice == 4) {
            player.usePotion();
        }
        else {
            cout << "잘못된 입력입니다. 턴을 넘깁니다.\n";
        }

        if (monster->isDead()) {
            cout << monster->getName() << "을(를) 처치했습니다!\n";
            monster->onDeath(player);

            delete monster;

            player.resetBattleBuffs();

            if (player.isDead()) {
                return false;
            }

            return true;
        }

        monster->executeIntent(player);

        player.decreaseDebuffs();
    }

    delete monster;

    player.resetBattleBuffs();

    return false;
}