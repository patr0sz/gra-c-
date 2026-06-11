#ifndef ENEMY_H
#define ENEMY_H

#include "GameCharacter.h"

class Enemy : public GameCharacter { // dziedziczenie
public:
    Enemy(std::string n, int l) : GameCharacter(n, l) {}
    virtual ~Enemy() override = default;

    virtual int obliczZloto() const { return lvl * 10; } // metody wirtualne zapewniające polimorfizm
    virtual int obliczExp() const { return lvl * 20; }
    
    virtual void pokazStatus() const override {
        std::cout << "PRZECIWNIK: " << nazwa << " (Lvl " << lvl << ")\n";
    }
};

class BossEnemy : public Enemy { // dziedziczenie kolejnego stopnia/polimorfizm
public:
    BossEnemy(std::string n, int l) : Enemy(n + " (BOSS)", l) {}
    
    virtual int obliczZloto() const override { return lvl * 25; } // nadpisanie metody wirtualnej
    virtual int obliczExp() const override { return lvl * 40; }
    
    virtual void pokazStatus() const override {
        std::cout << "POTĘŻNY PRZECIWNIK: " << nazwa << " (Lvl " << lvl << ") !!!\n";
    }
};

#endif