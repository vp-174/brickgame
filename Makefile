###################### ALL FLAGS ####################

CC = g++ #-fsanitize=address
CFLAGS = -Wall -Werror -Wextra -std=c++17

GCOVFLAGS = -fprofile-arcs -ftest-coverage

OS = $(shell uname)

# Windows detection (MSYS2/MinGW)
ifneq ($(filter MINGW% MSYS% CLANG%,$(OS)),)
IS_WINDOWS = 1
EXE_EXT = .exe
else
IS_WINDOWS = 0
EXE_EXT =
endif

# static linking flags
ifeq ($(OS), Linux)
STATIC_FLAGS = -static-libgcc -static-libstdc++ -static
else
STATIC_FLAGS = -static-libgcc -static-libstdc++ -static
endif

# ncurses
ifeq ($(OS), Linux)
NCURSES = /usr/lib/x86_64-linux-gnu/libncurses.a /usr/lib/x86_64-linux-gnu/libtinfo.a
NCURSESFLAGS =
else
NCURSES = -lncurses
NCURSESFLAGS = -lncurses
endif

# test flags
ifeq ($(OS), Linux)
TESTFLAGS = -pthread -lrt -lsubunit -lgtest -lpthread --coverage
else
TESTFLAGS = -lgtest -static
endif

###################### TARGETS ######################

GAME_NAME = brick_game_cli_view$(EXE_EXT)
DESKTOP_NAME = appbrick_game_desktop_view$(EXE_EXT)

TEST_EXE := brickgame_tests$(EXE_EXT)

###################### PATHS / SOURCES ###############

SRC_FILES := $(shell find . -name '*.cpp' -o -name '*.h')

DIST_SRC = ./Makefile ./main.* ./gui ./sound ./images ./fonts ./brick_game ./controller

DOCS_DIR = documentation
BUILD_DIR := build
INSTALL_DIR = bin
DIST_DIR = BrickGame-2.0
GCOV_DIR = gcov_report

GAME_LIB = brickgame.a
GCOV_LIB = libgcov.a

######################################################

CPP = cppcheck --enable=all --suppress=missingIncludeSystem --std=c++17 --language=c++

AR:= ar rcs
RAN:= ranlib
RM:= rm -rf
MK:= mkdir -p

######################################################

all: clean install

install: install_console install_desktop

uninstall:
	@$(RM) $(INSTALL_DIR)
	@echo ""
	@echo "[ UNINSTALLED ]"
	@echo ""

# console UI (static build)
install_console: build_dir install_dir $(GAME_LIB)
	$(CC) $(CFLAGS) $(STATIC_FLAGS) main.cpp gui/cli/brick_game_cli_view.cpp $(BUILD_DIR)/$(GAME_LIB) -DCLI -o $(INSTALL_DIR)/$(GAME_NAME) $(NCURSES) $(NCURSESFLAGS)

# graphic UI (uses CMake + Qt6)
install_desktop: build_dir install_dir
	@$(MK) temp
	@QT6_STATIC_DIR=/opt/Qt/6.9.0/static cd temp && cmake .. -DCMAKE_BUILD_TYPE=Release 2>&1 || { echo "[WARN] Qt6 CMake build skipped (not configured)"; $(RM) temp; exit 0; }
	@if [ -f temp/Makefile ]; then \
		cd temp && cmake --build . --target appbrick_game_desktop_view -- -j$$(nproc 2>/dev/null || echo 4) 2>&1 && \
		cp -f appbrick_game_desktop_view$(EXE_EXT) ../$(INSTALL_DIR)/$(DESKTOP_NAME) 2>/dev/null || \
		cp -f appbrick_game_desktop_view ../$(INSTALL_DIR)/$(DESKTOP_NAME) 2>/dev/null; \
	fi
	@$(RM) temp

test_start_echo:
	@echo ""
	@printf "\033[32m[ START TEST :: `date '+%Y-%m-%d / %H:%M:%S'` ]\033[0m\n"
	@echo ""

tests: test_start_echo clean build_dir $(GCOV_LIB)
	$(CC) -g $(CFLAGS) tests/*.cpp $(BUILD_DIR)/$(GCOV_LIB) $(TESTFLAGS) -o $(TEST_EXE)
	./$(TEST_EXE)
ifneq ($(IS_WINDOWS),1)
	@geninfo . -o coverage.info 2>/dev/null || true
	@lcov --remove coverage.info '/usr/*' -o coverage.info 2>/dev/null || true
	@genhtml coverage.info --output-directory gcov_report 2>/dev/null || true
endif

$(GAME_LIB):
	$(CC) $(CFLAGS) -c brick_game/snake/snake_model.cpp -o $(BUILD_DIR)/snake_model.o
	$(CC) $(CFLAGS) -c brick_game/tetris/tetris_model.cpp -o $(BUILD_DIR)/tetris_model.o
	$(AR) $(BUILD_DIR)/$(GAME_LIB) $(BUILD_DIR)/*.o
	$(RAN) $(BUILD_DIR)/$(GAME_LIB)

$(GCOV_LIB):
	$(CC) $(CFLAGS) $(GCOVFLAGS) -c brick_game/snake/snake_model.cpp -o $(BUILD_DIR)/snake_model.o
	$(CC) $(CFLAGS) $(GCOVFLAGS) -c brick_game/tetris/tetris_model.cpp -o $(BUILD_DIR)/tetris_model.o
	$(AR) $(BUILD_DIR)/$(GCOV_LIB) $(BUILD_DIR)/*.o
	$(RAN) $(BUILD_DIR)/$(GCOV_LIB)

install_dir:
	mkdir -p $(INSTALL_DIR)

build_dir:
	mkdir -p $(BUILD_DIR)

run_console:
	@$(INSTALL_DIR)/$(GAME_NAME)

run_desktop:
	@QT_QPA_PLATFORM=xcb $(INSTALL_DIR)/$(DESKTOP_NAME)

dist:
	mkdir -p $(DIST_DIR)
	cp -r $(DIST_SRC) $(DIST_DIR)
	tar -czf $(DIST_DIR).tar.gz $(DIST_DIR) 2>/dev/null || (echo "[WARN] tar not available, creating directory dist"; mv $(DIST_DIR) $(DIST_DIR)-dist)
	$(RM) $(DIST_DIR)

dvi:
	@doxygen ./Doxyfile 2>/dev/null || echo "[WARN] doxygen not installed"
	@cp ./fsm.png ./documentation/html 2>/dev/null || true

clean:
	@$(RM) $(GAME_NAME)
	@$(RM) $(BUILD_DIR)
	@$(RM) $(DOCS_DIR)
	@$(RM) $(INSTALL_DIR)
	@$(RM) highscore_tetris.txt
	@$(RM) highscore_snake.txt
	@$(RM) $(TEST_EXE)
	@$(RM) $(GCOV_DIR)
	@$(RM) gcov_test
	@$(RM) temp
	@$(RM) BrickGame-2.0.tar.gz
	@$(RM) *.gcda *.gcno
	@$(RM) coverage.info

	@echo ""
	@echo "[ CLEANED ]"
	@echo ""

 ###################### CLANG-FORMAT ######################

clang:
	@clang-format --style=Google -i $(SRC_FILES) 2>/dev/null || echo "[WARN] clang-format not installed"
	@clang-format --style=Google -n $(SRC_FILES) 2>/dev/null || true
	@echo ""
	@echo "Clang-format [ OK ]"
	@echo ""

 ######################## CPP CHECK ########################

cpp:
	@$(CPP) $(SRC_FILES) 2>/dev/null || echo "[WARN] cppcheck not installed"

###################### CHECK INSTALLED PACKAGES ######################

check_pack:
	@command -v clang-format >/dev/null 2>&1 || { \
        if [ `uname` = "Linux" ]; then \
            echo >&2 "\033[33mInstall clang-format for GNU/Linux...\033[0m"; sudo apt-get install -y clang-format; \
        else \
            echo >&2 "\033[33mInstall clang-format for your system...\033[0m"; \
        fi; \
    }

	@command -v lcov >/dev/null 2>&1 || { \
        if [ `uname` = "Linux" ]; then \
            echo >&2 "\033[33mInstall lcov for GNU/Linux...\033[0m"; sudo apt-get install -y lcov; \
        fi; \
    }

	@command -v valgrind >/dev/null 2>&1 || { \
        if [ `uname` = "Linux" ]; then \
            echo >&2 "\033[33mInstall Valgrind for GNU/Linux...\033[0m"; sudo apt-get install -y valgrind; \
        fi; \
    }

install_gtest:
	git clone https://github.com/google/googletest || true
	cd googletest && mkdir -p build && cd build && cmake .. && make && sudo make install 2>/dev/null || \
	echo "[WARN] Install gtest manually: pacman -S mingw-w64-x86_64-gtest"
