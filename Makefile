# Compiler and flags
CXX      := g++
CXXFLAGS := -Wall $(shell fltk-config --cxxflags)
LDFLAGS  := $(shell fltk-config --ldflags)

# Target
TARGET   := editor
SRC      := editor.cpp

# Rules
all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)
