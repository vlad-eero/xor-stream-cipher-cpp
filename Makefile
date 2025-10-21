CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = xor-stream-cipher
SOURCE = main.cpp
TEST_TARGET = test
TEST_SOURCE = test.cpp

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

$(TEST_TARGET): $(TEST_SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) $(TEST_SOURCE) -lgtest -lgtest_main -pthread

run-test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) test output.txt

.PHONY: clean run-test