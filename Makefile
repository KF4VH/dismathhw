CXX := c++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Werror

TARGET := main
SOURCES := main.cpp permutation.cpp arrangements.cpp combinations.cpp
HEADERS := permutation.h arrangements.h combinations.h

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@

run test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
