#include "TileMap.h"

#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <sstream>
#include <cstdlib>
#include <ctime>

using namespace std;

TileMap::TileMap() {
    srand((unsigned int)time(nullptr));

    gold = 100;

    initMap();
    generateMap();

    playerX = SIZE / 2;
    playerY = SIZE / 2;
}

void TileMap::initMap() {
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            map[y][x] = '.';
        }
    }
}

void TileMap::generateMap() {
    vector<char> rooms;

    for (int i = 0; i < 16; i++) rooms.push_back('M');
    for (int i = 0; i < 4; i++) rooms.push_back('S');
    rooms.push_back('B');
    for (int i = 0; i < 8; i++) rooms.push_back('E');

    while (rooms.size() < SIZE * SIZE) {
        rooms.push_back('.');
    }

    random_device rd;
    mt19937 gen(rd());
    shuffle(rooms.begin(), rooms.end(), gen);

    int index = 0;

    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            map[y][x] = rooms[index++];
        }
    }

    playerX = SIZE / 2;
    playerY = SIZE / 2;

    map[playerY][playerX] = '.';
}

vector<string> TileMap::getMapLines() const {
    vector<string> lines;

    lines.push_back("===== 16x16 Tile Map =====");

    for (int y = 0; y < SIZE; y++) {
        stringstream ss;

        for (int x = 0; x < SIZE; x++) {
            if (x == playerX && y == playerY) {
                ss << "P ";
            }
            else {
                ss << map[y][x] << " ";
            }
        }

        lines.push_back(ss.str());
    }

    return lines;
}

bool TileMap::movePlayerOneStep(int dx, int dy) {
    int newX = playerX + dx;
    int newY = playerY + dy;

    if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
        return false;
    }

    playerX = newX;
    playerY = newY;

    return true;
}

char TileMap::getCurrentTile() const {
    return map[playerY][playerX];
}

void TileMap::clearCurrentTile() {
    map[playerY][playerX] = '.';
}

int TileMap::getPlayerX() const {
    return playerX;
}

int TileMap::getPlayerY() const {
    return playerY;
}

int TileMap::getGold() const {
    return gold;
}

const char* TileMap::getTileName(char tile) const {
    switch (tile) {
    case 'M': return "몬스터 방";
    case 'S': return "상점";
    case 'B': return "보스방";
    case 'E': return "이벤트 방";
    case '.': return "빈 방";
    default: return "알 수 없음";
    }
}

void TileMap::openShop(Player& player) {
    shop.open(gold, player);
}

void TileMap::monsterReward() {
    cout << "\n===== 몬스터 처치 보상 =====\n";

    int rewardGold = rand() % 51 + 50;

    cout << "골드 보상: " << rewardGold << " G\n";
    cout << "받으시겠습니까? (y/n): ";

    char choice;
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        gold += rewardGold;
        cout << "골드를 획득했습니다.\n";
        cout << "현재 골드: " << gold << " G\n";
    }
    else {
        cout << "골드를 받지 않았습니다.\n";
    }

    if (rand() % 100 < 20) {
        cout << "\n포션이 드랍되었습니다.\n";
        cout << "현재 구조에서는 포션 보상은 아직 Player에 직접 연결되지 않았습니다.\n";
        cout << "받으시겠습니까? (y/n): ";
        cin >> choice;

        if (choice == 'y' || choice == 'Y') {
            cout << "포션을 획득했습니다. 단, 현재 보상 포션은 실제 개수에는 반영되지 않습니다.\n";
        }
        else {
            cout << "포션을 받지 않았습니다.\n";
        }
    }
    else {
        cout << "\n포션은 드랍되지 않았습니다.\n";
    }

    system("pause");
}