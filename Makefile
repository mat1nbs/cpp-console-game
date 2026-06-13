CXX = g++
CXXFLAGS = -std=c++17 -Wall
SRC = src/main.cpp
OUT = game

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT)
