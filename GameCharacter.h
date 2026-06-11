#ifndef GAMECHARACTER_H
#define GAMECHARACTER_H

#include <string>
#include <iostream>

template <typename T> // własny szablon funkcji
T ogranicz(T wartosc, T min_w, T max_w) {
    if (wartosc < min_w) return min_w;
    if (wartosc > max_w) return max_w;
    return wartosc;
}

// Klasa abstrakcyjna (Wymaganie 1)
class GameCharacter {
protected:
    std::string nazwa;
    int lvl;
public:
    GameCharacter(std::string n, int l) : nazwa(n), lvl(l) {}
    virtual ~GameCharacter() {} // wirtualny destruktor
    
    virtual void pokazStatus() const = 0; // czysto wirtualna metoda
    
    int getLvl() const { return lvl; }
    std::string getNazwa() const { return nazwa; }
};

#endif