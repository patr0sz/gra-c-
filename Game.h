#ifndef GAME_H
#define GAME_H

#include <vector> // szablony STL
#include <string>
#include <memory>
#include <fstream>
#include <algorithm> // algorytmy STL
#include "Player.h"
#include "Enemy.h"

class Game {
private:
    Player gracz;
    std::unique_ptr<Enemy> obecny_wrog; // inteligentny wskaźnik polimorficzny
    bool gra_trwa;
    bool nowy_wrog;
    std::vector<std::string> nazwy_wrogow; // kontener STL vector

    void wczytajNazwyWrogow();
    void generujPrzeciwnika();
    void pokazInterfejs();
    void obslugaWalki(int typ_ataku);
    void atakWroga();
    void shop();
    void save();
    void load();
    int getInt(const std::string& txt);
    void czysc();

public:
    Game();
    void play();
};

#endif