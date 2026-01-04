CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic
LDFLAGS  := -lsfml-graphics -lsfml-window -lsfml-system

SRC := \
	src/main.cc \
	src/Game.cc \
	src/Play.cc \
	src/Menu.cc \
	src/Map.cc \
	src/Sprite.cc \
	src/GameOver.cc \
	src/Character.cc \
	src/Enemy.cc \
	src/FemaleOrc.cc \
	src/MaleOrc.cc \
	src/Player.cc \
	src/Projectile.cc

OBJ := $(SRC:.cc=.o)

TARGET := game

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

re: clean all

