CXX = g++
CXXFLAGS = -std=c++17 -Wall -pthread -Iinclude
SRC = src/main.cpp src/proxy.cpp src/logger.cpp src/filter.cpp src/config.cpp src/cache.cpp src/auth.cpp src/signal_handler.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = main

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)
src/%.o: src/%.cpp include/%.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJ)
