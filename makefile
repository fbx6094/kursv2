all: client.exe server.exe

client.exe: client.cpp 
	g++ -I"sockpp\include" -D_WIN32_WINNT=0x0600 client.cpp $(wildcard sockpp/src/*.cpp) -o client.exe -lgdiplus -lole32 -lgdi32 -lws2_32

server.exe: server.cpp 
	g++ -I"sockpp\include" -D_WIN32_WINNT=0x0600 server.cpp $(wildcard sockpp/src/*.cpp) -I"SDL2\x86_64-w64-mingw32\include\SDL2" -I"SDL2_image\x86_64-w64-mingw32\include\SDL2" -o server.exe -lws2_32 -L"SDL2\x86_64-w64-mingw32\lib" -L"SDL2_image\x86_64-w64-mingw32\lib" -lmingw32 -lSDL2main -lSDL2_image -lSDL2

clean:
	rm -f *.exe *.jpg