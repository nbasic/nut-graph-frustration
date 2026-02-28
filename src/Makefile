CXX = g++
CXXFLAGS = -std=c++20 -O2 -Wall -Wextra 
BOOST_LIBS = -lboost_program_options

TARGETS = frustration frustration64

# Sources
SRC = frustration.cpp

# Object files
OBJ32 = $(SRC:.cpp=.32.o)
OBJ64 = $(SRC:.cpp=.64.o)

all: $(TARGETS)

# Linking rules
frustration: $(OBJ32)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(BOOST_LIBS)

frustration64: $(OBJ64)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(BOOST_LIBS)

# Compilation rules
%.32.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.64.o: %.cpp
	$(CXX) $(CXXFLAGS) -DMODE_64BIT -c $< -o $@

clean:
	rm -f *.32.o *.64.o $(TARGETS)
