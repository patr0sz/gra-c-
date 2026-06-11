#ifndef PLAYER_H
#define PLAYER_H

#include "GameCharacter.h"

enum ClassType { CLASS_NONE = 0, CLASS_WARRIOR = 1, CLASS_MAGE = 2 };

class Player : public GameCharacter {
private:
    int exp, exp_max, zycia, dzien, bonus, gold, mana, mana_max;
    ClassType klasa;

public:
    Player(); // konstruktor domyślny
    Player(const Player& obj); // konstruktor kopiujący
    virtual ~Player() override; // destruktor

    virtual void pokazStatus() const override; // polimorfizm

    Player& operator+=(int dodaj_gold); // przeciążenie operatora(wygodne dodawanie/odejmowanie złota)

    friend std::ostream& operator<<(std::ostream& os, const Player& p);  // deklaracja przyjaciela

    // Gettery i Settery
    int getZycia() const { return zycia; }
    void modyfikujZycia(int x) { zycia += x; }
    int getMana() const { return mana; }
    int getManaMax() const { return mana_max; }
    void modyfikujMana(int x) { mana = ogranicz(mana + x, 0, mana_max); }
    int getGold() const { return gold; }
    int getBonus() const { return bonus; }
    void dodajBonus(int b) { bonus += b; }
    int getDzien() const { return dzien; }
    void nastepnyDzien() { dzien++; }
    ClassType getKlasa() const { return klasa; }
    int getExp() const { return exp; }
    int getExpMax() const { return exp_max; }
    
    void ustawStatystyki(int l, int e, int em, int hp, int d, int b, int g, int m, int mm, ClassType k);
    void wybierzKlase(int wybor);
    void dodajExp(int e);
};

#endif