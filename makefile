.PHONY: build
build:
	cmake --build build

run: build
	./build/Webber
