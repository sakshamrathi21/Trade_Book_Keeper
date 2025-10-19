CXX = g++
CXXFLAGS = -Wall -O2 -std=c++17

TARGET = book_keeper_test

SRCS = client.cpp book_keeper.cpp test_book_keeper.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
