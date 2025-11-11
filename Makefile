# Simple Makefile
CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Iinclude
SRC = src/main.cpp src/PLMManager.cpp src/Product.cpp src/ChangeRequest.cpp src/Version.cpp src/BOMItem.cpp src/Metadata.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = plm_sim


all: $(TARGET)


$(TARGET): $(SRC)
$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)


clean:
rm -f $(TARGET) *.o


.PHONY: all clean