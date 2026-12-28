.PHONY: all reload build rebuild run clean force-clean

BUILD_DIR = build
EXE_PATH = $(BUILD_DIR)/bin/application.exe

all: build

reload:
	cmake -G Ninja \
		-DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
		-DCMAKE_BUILD_TYPE=Debug -B $(BUILD_DIR)

build:
	cmake --build $(BUILD_DIR)

rebuild: clean reload build

run:
	$(EXE_PATH) $(ARGS)

clean:
	ninja -C $(BUILD_DIR) -t clean

force-clean:
	cmake -E remove_directory $(BUILD_DIR)
