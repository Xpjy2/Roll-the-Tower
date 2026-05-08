#ifndef TILEMAP_H
#define TILEMAP_H

#include <vector>
#include <string>
#include "Shop.h"
#include "Player.h"

class TileMap {
private:
    static const int SIZE = 16;

    char map[SIZE][SIZE];

    int playerX;
    int playerY;

    int gold;
    Shop shop;

public:
    TileMap();

    void initMap();
    void generateMap();

    std::vector<std::string> getMapLines() const;

    bool movePlayerOneStep(int dx, int dy);

    char getCurrentTile() const;
    void clearCurrentTile();

    int getPlayerX() const;
    int getPlayerY() const;
    int getGold() const;

    const char* getTileName(char tile) const;

    void openShop(Player& player);
    void monsterReward();
};

#endif