#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "TileMap.h"
#include "Player.h"
#include <vector>
#include <string>

class GameManager {
private:
    TileMap map;
    Player player;

    int diceValue;
    int moveCount;
    int diceChance;

    bool isRunning;

public:
    GameManager();

    void start();
    void printGameScreen() const;

    void printDiceImageLines(int value, std::vector<std::string>& lines) const;

    void handleInput(char input);
    void rollDice();
    void movePlayer(char input);
    void handleTileEvent();
};

#endif