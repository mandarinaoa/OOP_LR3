FLAGS = -std=c++17 -Wall -Wextra
INCLUDES = -Iinclude $(addprefix -I,$(wildcard include/*/))
SOURCES = $(wildcard src/*.cpp src/*/*.cpp)
HEADERS = $(wildcard include/*.h include/*/*.h)

game: $(SOURCES) $(HEADERS)
	g++ $(FLAGS) $(INCLUDES) $(SOURCES) -o game

run: game
	./game

clean:
	rm -f game