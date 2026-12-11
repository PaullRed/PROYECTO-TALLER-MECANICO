CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -MMD -MP
CPPFLAGS := -I.
TARGET := taller.exe

MODULE_DIRS := taller vehiculos mecanicos repuestos ordenes persistencia interfaz utilidades mantenimiento reportes
SOURCES := main.cpp $(foreach dir,$(MODULE_DIRS),$(wildcard $(dir)/*.cpp))
OBJECTS := $(SOURCES:.cpp=.o)
DEPENDENCIES := $(OBJECTS:.o=.d)
TEST_EXECUTABLES := $(wildcard pruebas/*.exe)
CLEAN_FILES := $(OBJECTS) $(DEPENDENCIES) $(TARGET) $(TEST_EXECUTABLES)

# GNU Make en MinGW no siempre dispone de rm.exe. En Windows se limpia
# mediante PowerShell; en Linux/macOS se utiliza rm -f.
empty :=
space := $(empty) $(empty)
comma := ,

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

%.o: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

ifeq ($(OS),Windows_NT)
clean:
	powershell -NoProfile -ExecutionPolicy Bypass -Command "Remove-Item -Force -ErrorAction SilentlyContinue -LiteralPath @($(subst $(space),$(comma),$(foreach file,$(CLEAN_FILES),'$(subst /,\,$(file))')))"
else
clean:
	rm -f $(CLEAN_FILES)
endif

-include $(DEPENDENCIES)
