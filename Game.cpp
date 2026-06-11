#include "Game.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <stdexcept> // obsługa wyjątków

#define CEL 10

Game::Game() : gra_trwa(true), nowy_wrog(true) {}

void Game::wczytajNazwyWrogow() {
    std::ifstream plik("enemies.txt");
    if (!plik.is_open()) {
        throw std::runtime_error("Błąd: Nie można otworzyć pliku enemies.txt!"); // rzucenie wyjątku
    }
    
    std::string linia;
    while (std::getline(plik, linia)) {
        if (!linia.empty()) {
            nazwy_wrogow.push_back(linia);
        }
    }
    plik.close();

    if (nazwy_wrogow.empty()) {
        nazwy_wrogow.push_back("DUCH");
    }

    std::sort(nazwy_wrogow.begin(), nazwy_wrogow.end()); // użycie iteratorów oraz algorytmu STL std::sort
}

void Game::generujPrzeciwnika() {
    if (nowy_wrog) {
        int ktory = rand() % nazwy_wrogow.size();
        int lvl_wroga = gracz.getLvl() + (rand() % 6 - 1);
        lvl_wroga = ogranicz(lvl_wroga, 1, 11); // wywołanie własnego szablonu funkcji

        if (rand() % 5 == 0) { // dynamiczne i polimorficzne przypisanie obiektu(zwykły wróg lub boss)
            obecny_wrog = std::make_unique<BossEnemy>(nazwy_wrogow[ktory], lvl_wroga);
        } else {
            obecny_wrog = std::make_unique<Enemy>(nazwy_wrogow[ktory], lvl_wroga);
        }
        nowy_wrog = false;
    }
}

void Game::pokazInterfejs() {
    int szansa = 65 + (gracz.getLvl() - obecny_wrog->getLvl()) * 10 + gracz.getBonus();
    szansa = ogranicz(szansa, 1, 95);

    gracz.pokazStatus();
    obecny_wrog->pokazStatus(); // wywołanie polimorficzne metody wirtualnej

    std::cout << "Nagroda: " << obecny_wrog->obliczZloto() << " zlota, " << obecny_wrog->obliczExp() 
              << " EXP | Szansa: " << szansa << "%\n\n";
    std::cout << "1. Atak zwykly\n";
    if (gracz.getKlasa() == CLASS_MAGE) std::cout << "2. Kula Ognia (Koszt 12 Many, +25% szansy)\n";
    else std::cout << "2. Potezny Cios (Koszt 12 Many, +25% szansy)\n";
    std::cout << "3. Odpusc (+1 dzien, +5 many)\n4. Sklep\n5. Zapis\n6. Koniec\n";
}

void Game::atakWroga() {
    int los_e = rand() % 100;
    if (los_e < 15) {
        std::cout << "\n>>> PRZECIWNIK ZADAJE CIOS KRYTYCZNY! <<<\nTracisz 2 punkty zycia!\n\n";
        gracz.modyfikujZycia(-2);
    } else {
        std::cout << "\nPorazka! Przeciwnik Cie trafia.\nTracisz 1 punkt zycia.\n\n";
        gracz.modyfikujZycia(-1);
    }
    nowy_wrog = true;
}

void Game::obslugaWalki(int typ_ataku) {
    int szansa = 65 + (gracz.getLvl() - obecny_wrog->getLvl()) * 10 + gracz.getBonus();
    szansa = ogranicz(szansa, 1, 95);

    int gold_rew = obecny_wrog->obliczZloto(); // wywołanie polimorficzne
    int exp_rew = obecny_wrog->obliczExp();

    if (typ_ataku == 1) { // atak zwykły
        if ((rand() % 100) < szansa) {
            std::cout << "\nWygrana! +" << gold_rew << " zlota, +" << exp_rew << " EXP\n\n";
            gracz += gold_rew; // wykorzystanie przeciążonego operatora +=
            gracz.dodajExp(exp_rew);
            nowy_wrog = true;
        } else {
            atakWroga();
        }
        gracz.nastepnyDzien();
    } else if (typ_ataku == 2) { // atak specjalny
        if (gracz.getMana() >= 12) {
            gracz.modyfikujMana(-12);
            std::cout << "\nUzywasz umiejetnosci specjalnej!\n";
            int kryt = ogranicz(szansa + 25, 1, 98);
            if ((rand() % 100) < kryt) {
                std::cout << ">>> KRYTYCZNE TRAFIENIE! <<<\nWygrana! +" << gold_rew << " zlota, +" << exp_rew << " EXP\n\n";
                gracz += gold_rew;
                gracz.dodajExp(exp_rew);
                nowy_wrog = true;
            } else {
                std::cout << ">>> Uniknal ataku specjalnego! <<<\n";
                atakWroga();
            }
            gracz.nastepnyDzien();
        } else {
            std::cout << "\nMasz za malo Many!\n";
        }
    }
}

void Game::shop() {
    int sklep = 1, cena1 = 50, cena2 = 120, cena3 = 100;
    while (sklep) {
        czysc();
        std::cout << "SKLEP\nTwoje Zloto: " << gracz.getGold() << " | Bonus: +" << gracz.getBonus() << "%\n\n";
        std::cout << "1. Naszyjnik (+2%) [Cena: " << cena1 << "]\n";
        std::cout << "2. Pierscien (+5%) [Cena: " << cena2 << "]\n";
        std::cout << "3. Eliksir Zycia (+1 HP) [Cena: " << cena3 << "]\n";
        std::cout << "4. Wyjscie\n";
        int odp = getInt("Wybor: ");
        if (odp == 1 && gracz.getGold() >= cena1) {
            gracz += -cena1; gracz.dodajBonus(2); std::cout << "Kupiono Naszyjnik!\n"; getInt("[ENTER]");
        } else if (odp == 2 && gracz.getGold() >= cena2) {
            gracz += -cena2; gracz.dodajBonus(5); std::cout << "Kupiono Pierscien!\n"; getInt("[ENTER]");
        } else if (odp == 3 && gracz.getGold() >= cena3) {
            if (gracz.getZycia() < 5) {
                gracz += -cena3; gracz.modyfikujZycia(1); std::cout << "Wypiles eliksir!\n";
            } else std::cout << "Pelne zdrowie!\n";
            getInt("[ENTER]");
        } else if (odp == 4) {
            sklep = 0;
        }
    }
}

void Game::save() {
    std::ofstream f("save.txt");
    if (!f.is_open()) throw std::runtime_error("Blad zapisu gry!");
    f << gracz.getLvl() << " " << gracz.getExp() << " " << gracz.getExpMax() << " "
      << gracz.getZycia() << " " << gracz.getDzien() << " " << gracz.getBonus() << " "
      << gracz.getGold() << " " << gracz.getMana() << " " << gracz.getManaMax() << " "
      << static_cast<int>(gracz.getKlasa()) << "\n";
    f.close();
    std::cout << "Zapisano stan gry do save.txt!\n";
    getInt("[ENTER]");
}

void Game::load() {
    std::ifstream f("save.txt");
    if (!f.is_open()) throw std::runtime_error("Brak pliku zapisu!");
    int lvl, exp, em, hp, d, b, g, m, mm, k_int;
    if (f >> lvl >> exp >> em >> hp >> d >> b >> g >> m >> mm >> k_int) {
        gracz.ustawStatystyki(lvl, exp, em, hp, d, b, g, m, mm, static_cast<ClassType>(k_int));
        std::cout << "Wczytano stan gry!\n";
        nowy_wrog = true;
    }
    f.close();
    getInt("[ENTER]");
}

int Game::getInt(const std::string& txt) {
    std::cout << txt;
    std::string wejscie;
    std::getline(std::cin, wejscie);
    try {
        return std::stoi(wejscie);
    } catch (...) {
        return 0;
    }
}

void Game::czysc() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void Game::play() {
    srand(static_cast<unsigned int>(time(nullptr)));
    
    try { // klauzula try-catch przy ładowaniu zasobów
        wczytajNazwyWrogow();
    } catch (const std::exception& e) {
        std::cerr << e.what() << " Uruchamianie z domyslnym przeciwnikiem.\n";
    }

    std::cout << "Zaladowane i posortowane typy potworow: "; // zakresowa pętla for wypisująca posortowanych wrogów
    for (const auto& nazwa : nazwy_wrogow) {
        std::cout << "[" << nazwa << "] ";
    }
    std::cout << "\n\n";

    std::cout << "1. Nowa gra\n2. Wczytaj\n";
    int wybor = getInt("> ");
    if (wybor == 2) {
        try {
            load();
        } catch (...) {
            std::cout << "Nie udalo sie wczytac. Rozpoczynanie nowej gry.\n";
            wybor = 1;
        }
    }
    
    if (wybor == 1) {
        std::cout << "=== TWORZENIE POSTACI ===\n1. WOJOWNIK\n2. MAG\n";
        int kl = getInt("Twoj wybor: ");
        gracz.wybierzKlase(kl);
    }

    Player kopiaBezpieczenstwa(gracz); // wykorzystanie konstruktora kopiującego + wypisanie przyjacielem klasy
    std::cout << "--- Wygenerowano obiekt zapasowy: " << kopiaBezpieczenstwa << " ---\n\n";

    while (gra_trwa) {
        if (gracz.getZycia() <= 0) {
            std::cout << "\nPRZEGRALES. Przetrwano dni: " << gracz.getDzien() << "\n";
            break;
        }
        if (gracz.getLvl() >= CEL) {
            std::cout << "WYGRANA! Cel osiagniety w " << gracz.getDzien() << " dni!\n";
            break;
        }

        generujPrzeciwnika();
        pokazInterfejs();
        int dec = getInt("Decyzja: ");

        if (dec == 1) obslugaWalki(1);
        else if (dec == 2) obslugaWalki(2);
        else if (dec == 3) {
            std::cout << "\nOdpoczywasz...\n";
            gracz.modyfikujMana(5);
            gracz.nastepnyDzien();
            nowy_wrog = true;
        }
        else if (dec == 4) shop();
        else if (dec == 5) {
            try { save(); } catch(const std::exception& e) { std::cout << e.what() << "\n"; getInt("[ENTER]"); }
        }
        else if (dec == 6) gra_trwa = false;
    }
}