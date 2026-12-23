CXXFLAGS = -std=c++20 -O1 -g -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined -pthread

# make l03   builds and runs lesson 3
l%:
	@mkdir -p build
	@$(CXX) $(CXXFLAGS) $(wildcard l$*_*.cpp) -o build/l$* && ./build/l$*

all: $(foreach f,$(sort $(wildcard l*.cpp)),$(firstword $(subst _, ,$(f))))
