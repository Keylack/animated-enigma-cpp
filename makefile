CXX = g++
CXXFLAGS = -g -std=c++20 -Wall -Wextra -O2 -Iinclude
LDLIBS = -lSDL2

SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:.cpp=.o)

TARGET = raytracer


all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDLIBS)


src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEP)

clean: 
	rm -f $(OBJ) $(DEP) $(TARGET) 

.PHONY: all clean
