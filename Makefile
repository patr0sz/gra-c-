CXX=g++
CXXFLAGS=-Wall -std=c++17

ifeq ($(OS),Windows_NT)
    RM = del /Q /F
    TARGET = main.exe
else
    RM = rm -f
    TARGET = main
endif

all: $(TARGET)

$(TARGET): main.o Game.o Player.o
	$(CXX) $(CXXFLAGS) -o $(TARGET) main.o Game.o Player.o

main.o: main.cpp Game.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Game.o: Game.cpp Game.h Player.h Enemy.h GameCharacter.h
	$(CXX) $(CXXFLAGS) -c Game.cpp

Player.o: Player.cpp Player.h GameCharacter.h
	$(CXX) $(CXXFLAGS) -c Player.cpp

clean:
	$(RM) *.o $(TARGET)