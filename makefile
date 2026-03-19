CXX = g++
CXXFLAGS = -Wall -std=c++17
LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
SRCS = main.cpp grid.cpp colors.cpp position.cpp parentBlockClass.cpp childBlockClasses.cpp setup.cpp
TARGET = tetris

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

clean:
	del $(TARGET).exe