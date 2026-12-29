# Unix (Linux, macOS). For other systems use CMakeLists.txt.
#   make        - build ./final_points
#   make run    - build and start the program
#   make clean  - remove everything created by the build

CXX      ?= g++
CXXFLAGS ?= -O2 -Wall -Wextra
CXXFLAGS += -std=c++17
CPPFLAGS += -Iinclude -MMD -MP

TARGET  := final_points
OBJECTS := $(patsubst src/%.cpp,obj/%.o,$(wildcard src/*.cpp))

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

obj/%.o: src/%.cpp | obj
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c -o $@ $<

obj:
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

clean:
	$(RM) -r obj $(TARGET)

-include $(OBJECTS:.o=.d)

.PHONY: all run clean
