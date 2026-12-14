CXX := g++
SRC := $(wildcard src/*.cpp)

GEXCLUDES := src/main.cpp src/menuPrincipal.cpp src/simulacion.cpp
GSRC := $(wildcard graficos/*.cpp) $(filter-out $(GEXCLUDES), $(SRC))

LDFLAGS_STATIC := -static-libgcc -static-libstdc++
GCXXFLAGS := $(LDFLAGS_STATIC) -mwindows -lsfml-graphics -lsfml-window -lsfml-system

ProjectName := $(notdir $(CURDIR))
TARGETDIR := output
TARGET := $(TARGETDIR)/$(ProjectName).exe

build-cli:
	$(CXX) $(SRC) -o $(TARGETDIR)/$(ProjectName)CLI.exe

build-gui:
	$(CXX) $(GSRC) -o $(TARGETDIR)/$(ProjectName)GUI.exe $(GCXXFLAGS)

debug:
	$(CXX) -g -O0 $(GSRC) -o $(TARGETDIR)/$(ProjectName)Debug.exe $(GCXXFLAGS)
	gdb $(TARGET)

release:
	$(CXX) -O3 -DNDEBUG $(SRC) -o $(TARGETDIR)/EntregaFinalEq9CLI.exe $(LDFLAGS_STATIC)
	$(CXX) -O3 -DNDEBUG $(GSRC) -o $(TARGETDIR)/EntregaFinalEq9GUI.exe $(GCXXFLAGS)

run-cli:
	$(TARGETDIR)/$(ProjectName)CLI.exe

run-gui:
	$(TARGETDIR)/$(ProjectName)GUI.exe

run-debug:
	gdb $(TARGET)

run-release-cli:
	$(TARGETDIR)/EntregaFinalEq9CLI.exe

run-release-gui:
	$(TARGETDIR)/EntregaFinalEq9GUI.exe

clean:
	del $(TARGETDIR)\*.exe