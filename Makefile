CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

ifeq ($(OS),Windows_NT)
TARGET = cafe.exe
else
TARGET = cafe
endif

$(TARGET): main.cpp cafe.cpp cafe.h
	$(CXX) $(CXXFLAGS) main.cpp cafe.cpp -o $(TARGET)
