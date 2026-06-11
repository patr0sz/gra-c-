#include "Player.h"

Player::Player() : GameCharacter("Bohater", 1), exp(0), exp_max(100), zycia(5), dzien(0), bonus(0), gold(0), mana(0), mana_max(0), klasa(CLASS_NONE) {}

Player::Player(const Player& obj) : GameCharacter(obj.nazwa, obj.lvl) { // implementacja konstruktora kopiującego
    exp = obj.exp;
    exp_max = obj.exp_max;
    zycia = obj.zycia;
    dzien = obj.dzien;
    bonus = obj.bonus;
    gold = obj.gold;
    mana = obj.mana;
    mana_max = obj.mana_max;
    klasa = obj.klasa;
}

Player::~Player() {}

void Player::pokazStatus() const {
    std::cout << "JA: Lvl " << lvl << " (EXP: " << exp << "/" << exp_max << ") | Zycia " << zycia 
              << " | Mana " << mana << "/" << mana_max << "\nZloto: " << gold << " | Dni: " << dzien << "\n";
}

Player& Player::operator+=(int dodaj_gold) {
    this->gold += dodaj_gold;
    return *this;
}

void Player::ustawStatystyki(int l, int e, int em, int hp, int d, int b, int g, int m, int mm, ClassType k) {
    lvl = l; exp = e; exp_max = em; zycia = hp; dzien = d; bonus = b; gold = g; mana = m; mana_max = mm; klasa = k;
}

void Player::wybierzKlase(int wybor) {
    if(wybor == CLASS_WARRIOR) {
        klasa = CLASS_WARRIOR; zycia = 5; mana = 20; mana_max = 20; bonus = 5;
    } else if(wybor == CLASS_MAGE) {
        klasa = CLASS_MAGE; zycia = 3; mana = 60; mana_max = 60; bonus = 0;
    } else {
        klasa = CLASS_NONE; zycia = 3; mana = 30; mana_max = 30; bonus = 0;
    }
}

void Player::dodajExp(int e) {
    exp += e;
    while(exp >= exp_max) {
        lvl++;
        exp -= exp_max;
        exp_max += 20;
        modyfikujMana(10);
        std::cout << ">>> AWANS! Nowy poziom: " << lvl << "! <<<\n\n";
    }
}

std::ostream& operator<<(std::ostream& os, const Player& p) { // implementacja operatora strumieniowego(przyjaciel klasy)
    os << "[Bohater: " << p.nazwa << " | Poziom: " << p.lvl << "]";
    return os;
}