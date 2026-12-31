CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

lab6: main.cpp input.cpp personA.cpp personB.cpp output.cpp common.h input.h personA.h personB.h output.h
	$(CXX) $(CXXFLAGS) main.cpp input.cpp personA.cpp personB.cpp output.cpp -o lab6

clean:
	rm -f lab6

.PHONY: clean
