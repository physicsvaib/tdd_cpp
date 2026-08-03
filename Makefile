run: build
	./test

build:
	g++ main.cpp src/Soundex/Soundex.cpp -std=c++17 -lgtest -lgmock -lpthread -o test
