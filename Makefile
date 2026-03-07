CXX := g++
CXX_WIN := x86_64-w64-mingw32-g++
CXX_MAC := clang++
CXXFLAGS = -O2 -std=c++17 -Wall -Wextra -static
TARGET = cbctl
SRC = cbctl.cpp
DIST = dist

all: build

build:
	mkdir -p $(DIST)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(DIST)/$(TARGET)

clean:
	rm -rf $(DIST)

linux:
	mkdir -p dist
	g++ -O2 -std=c++17 cbctl.cpp -o dist/cbctl-linux

windows:
	mkdir -p dist
	$(CXX_WIN) -O2 -std=c++17 cbctl.cpp -o dist/cbctl.exe

mac:
	mkdir -p dist
	$(CXX_MAC) -O2 -std=c++17 cbctl.cpp -o dist/cbctl-macos

release: linux windows mac
	cd dist && \
	tar -czf cbctl-linux.tar.gz cbctl-linux && \
	tar -czf cbctl-macos.tar.gz cbctl-macos && \
	zip cbctl-windows.zip cbctl.exe
