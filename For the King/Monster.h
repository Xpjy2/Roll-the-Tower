#ifndef MONSTER_H
#define MONSTER_H

#include "Player.h"
#include <string>

enum MonsterIntent {
    INTENT_ATTACK,
    INTENT_BLOCK,
    INTENT_BUFF,
    INTENT_DEBUFF
};

class Monster {
protected:
    std::string name;
    int hp;
    int maxHP;
    int block;
    int strength;
    int vulnerable;

    int burn;
    int damaged;

    MonsterIntent intent;

public:
    Monster(std::string name, int hp);
    virtual ~Monster();

    std::string getName() const;
    int getHP() const;
    int getBlock() const;
    int getVulnerable() const;
    int getBurn() const;
    int getDamaged() const;

    bool isDead() const;

    virtual void takeDamage(int damage);
    virtual void addBlock(int amount);
    virtual void addVulnerable(int turn);

    void addBurn(int amount);
    void applyBurnDamage();

    void addDamaged(int turn);

    virtual void decideIntent() = 0;
    virtual void showIntent() const = 0;
    virtual void executeIntent(Player& player) = 0;

    virtual void onTurnStart();
    virtual void onDeath(Player& player);
};

class JawWorm : public Monster {
public:
    JawWorm();

    void decideIntent() override;
    void showIntent() const override;
    void executeIntent(Player& player) override;
};

class BallBug : public Monster {
private:
    bool curlUsed;

public:
    BallBug();

    void takeDamage(int damage) override;

    void decideIntent() override;
    void showIntent() const override;
    void executeIntent(Player& player) override;
};

class SporeFungus : public Monster {
private:
    int growth;

public:
    SporeFungus();

    void onTurnStart() override;

    void decideIntent() override;
    void showIntent() const override;
    void executeIntent(Player& player) override;

    void onDeath(Player& player) override;
};

#endif