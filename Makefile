CXX := g++
SRC := $(wildcard src/*.cpp)

GEXCLUDES := src/main.cpp src/menuPrincipal.cpp
GSRC := $(wildcard graficos/*.cpp) $(filter-out $(GEXCLUDES), $(SRC))
GCXXFLAGS := -lsfml-graphics -lsfml-window -lsfml-system

ProjectName := $(notdir $(CURDIR))
TARGETDIR := output
TARGET := $(TARGETDIR)/$(ProjectName).exe

consola:
	$(CXX) $(SRC) -o $(TARGET)

.PHONY: graficos
graficos:
	$(CXX) $(GSRC) -o $(TARGET) $(GCXXFLAGS)

debug:
	$(CXX) -g -O0 $(GSRC) -o $(TARGET) $(GCXXFLAGS)
	gdb $(TARGET)

run:
	$(TARGET)

clean:
	del $(TARGET)