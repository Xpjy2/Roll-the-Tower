#ifndef PLAYER_H
#define PLAYER_H

enum WeaponType {
    WEAPON_BASIC,
    WEAPON_FIRE_AXE,
    WEAPON_ICE_SPEAR
};

class Player {
private:
    int hp;
    int maxHP;
    int block;
    int potionCount;

    int vulnerable;
    int weak;

    WeaponType weapon;
    int strength;
    int frostShield;
    bool hasChainArmor;

public:
    Player();

    int getHP() const;
    int getMaxHP() const;
    int getBlock() const;
    int getPotionCount() const;
    int getVulnerable() const;
    int getWeak() const;

    WeaponType getWeapon() const;
    const char* getWeaponName() const;

    int getStrength() const;
    int getFrostShield() const;
    bool getHasChainArmor() const;

    void setWeapon(WeaponType newWeapon);
    void buyChainArmor();

    void addStrength(int amount);
    void addFrostShield(int amount);
    void resetBattleBuffs();

    void addPotion(int amount);

    void addBlock(int amount);
    void takeDamage(int damage);
    void heal(int amount);
    void usePotion();

    int calculateAttackDamage(int baseDamage) const;

    void addVulnerable(int turn);
    void addWeak(int turn);

    void decreaseDebuffs();

    bool isDead() const;
};

#endif