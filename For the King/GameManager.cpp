#include "GameManager.h"
#include "Dice.h"
#include "Battle.h"

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

GameManager::GameManager() {
    srand((unsigned int)time(nullptr));

    diceValue = 0;
    moveCount = 0;
    diceChance = 10;
    isRunning = true;

    map.generateMap();
}

void GameManager::start() {
    while (isRunning && !player.isDead()) {
        printGameScreen();

        char input;
        cout << "\n입력: ";
        cin >> input;

        handleInput(input);
    }

    cout << "\n게임 종료\n";
}

void GameManager::printGameScreen() const {
    system("cls");

    vector<string> mapLines = map.getMapLines();
    vector<string> rightLines;

    rightLines.push_back("M : 몬스터");
    rightLines.push_back("S : 상점");
    rightLines.push_back("B : 보스");
    rightLines.push_back("E : 이벤트");
    rightLines.push_back(". : 빈방");
    rightLines.push_back("P : 플레이어");
    rightLines.push_back("");
    rightLines.push_back("주사위");

    printDiceImageLines(diceValue, rightLines);

    rightLines.push_back("");
    rightLines.push_back("결과: " + (diceValue == 0 ? string("-") : to_string(diceValue)));
    rightLines.push_back("남은 이동: " + to_string(moveCount));
    rightLines.push_back("남은 굴림: " + to_string(diceChance));
    rightLines.push_back("");
    rightLines.push_back("골드: " + to_string(map.getGold()) + " G");
    rightLines.push_back("HP: " + to_string(player.getHP()) + "/" + to_string(player.getMaxHP()));
    rightLines.push_back("포션: " + to_string(player.getPotionCount()));
    rightLines.push_back("무기: " + string(player.getWeaponName()));
    rightLines.push_back("");
    rightLines.push_back("R: 주사위");
    rightLines.push_back("W/A/S/D: 이동");
    rightLines.push_back("X: 이동 종료");
    rightLines.push_back("Q: 게임종료");

    int maxLines = (int)max(mapLines.size(), rightLines.size());
    int mapWidth = 36;

    for (int i = 0; i < maxLines; i++) {
        if (i < (int)mapLines.size()) {
            cout << mapLines[i];

            int space = mapWidth - (int)mapLines[i].length();
            if (space < 2) {
                space = 2;
            }

            for (int s = 0; s < space; s++) {
                cout << " ";
            }
        }
        else {
            for (int s = 0; s < mapWidth; s++) {
                cout << " ";
            }
        }

        if (i < (int)rightLines.size()) {
            cout << rightLines[i];
        }

        cout << "\n";
    }
}

void GameManager::printDiceImageLines(int value, vector<string>& lines) const {
    lines.push_back("+-------+");

    if (value == 1) {
        lines.push_back("|       |");
        lines.push_back("|   o   |");
        lines.push_back("|       |");
    }
    else if (value == 2) {
        lines.push_back("| o     |");
        lines.push_back("|       |");
        lines.push_back("|     o |");
    }
    else if (value == 3) {
        lines.push_back("| o     |");
        lines.push_back("|   o   |");
        lines.push_back("|     o |");
    }
    else if (value == 4) {
        lines.push_back("| o   o |");
        lines.push_back("|       |");
        lines.push_back("| o   o |");
    }
    else if (value == 5) {
        lines.push_back("| o   o |");
        lines.push_back("|   o   |");
        lines.push_back("| o   o |");
    }
    else if (value == 6) {
        lines.push_back("| o   o |");
        lines.push_back("| o   o |");
        lines.push_back("| o   o |");
    }
    else {
        lines.push_back("|       |");
        lines.push_back("|   ?   |");
        lines.push_back("|       |");
    }

    lines.push_back("+-------+");
}

void GameManager::handleInput(char input) {
    if (input == 'Q' || input == 'q') {
        isRunning = false;
        return;
    }

    if (input == 'R' || input == 'r') {
        rollDice();
        return;
    }

    if (input == 'X' || input == 'x') {
        moveCount = 0;
        diceValue = 0;
        return;
    }

    if (input == 'W' || input == 'w' ||
        input == 'A' || input == 'a' ||
        input == 'S' || input == 's' ||
        input == 'D' || input == 'd') {
        movePlayer(input);
        return;
    }

    cout << "잘못된 입력입니다.\n";
    system("pause");
}

void GameManager::rollDice() {
    if (moveCount > 0) {
        cout << "아직 이동 횟수가 남아 있습니다.\n";
        system("pause");
        return;
    }

    if (diceChance <= 0) {
        cout << "남은 주사위 굴리기 기회가 없습니다.\n";
        isRunning = false;
        system("pause");
        return;
    }

    diceValue = Dice::roll();
    moveCount = diceValue;
    diceChance--;

    cout << "주사위 결과: " << diceValue << "\n";
    system("pause");
}

void GameManager::movePlayer(char input) {
    if (moveCount <= 0) {
        cout << "먼저 주사위를 굴려야 합니다.\n";
        system("pause");
        return;
    }

    int dx = 0;
    int dy = 0;

    if (input == 'W' || input == 'w') {
        dy = -1;
    }
    else if (input == 'S' || input == 's') {
        dy = 1;
    }
    else if (input == 'A' || input == 'a') {
        dx = -1;
    }
    else if (input == 'D' || input == 'd') {
        dx = 1;
    }

    bool moved = map.movePlayerOneStep(dx, dy);

    if (!moved) {
        cout << "맵 밖으로 이동할 수 없습니다.\n";
        system("pause");
        return;
    }

    moveCount--;

    handleTileEvent();

    if (moveCount == 0) {
        diceValue = 0;
        cout << "이동 횟수를 모두 사용했습니다.\n";
        system("pause");
    }
}

void GameManager::handleTileEvent() {
    char tile = map.getCurrentTile();

    if (tile == '.') {
        return;
    }

    if (tile == 'M') {
        cout << "\n몬스터 방에 도착했습니다.\n";
        system("pause");

        bool win = Battle::startMonsterBattle(player);

        if (win) {
            map.monsterReward();
            map.clearCurrentTile();
        }
        else {
            isRunning = false;
        }

        return;
    }

    if (tile == 'S') {
        cout << "\n상점에 도착했습니다.\n";
        system("pause");

        map.openShop(player);

        map.clearCurrentTile();

        cout << "\n상점 이용이 끝났습니다.\n";
        cout << "남은 이동 횟수가 있으면 계속 이동할 수 있습니다.\n";
        system("pause");

        return;
    }

    if (tile == 'E') {
        cout << "\n이벤트 방입니다. 아직 구현되지 않았습니다.\n";
        system("pause");
        return;
    }

    if (tile == 'B') {
        cout << "\n보스방입니다. 아직 구현되지 않았습니다.\n";
        system("pause");
        return;
    }
}