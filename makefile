.PHONY: build
build:
	cmake --build build

PROGRAM_ARGS =
run: build
	./build/Webber ${PROGRAM_ARGS}
