**BrickGame** — популярная портативная консоль 90-ых годов с несколькими ~~тысячами~~ встроенными играми, разработана она была в Китае. Изначально эта игра была копией, разработанной в СССР и выпущенной Nintendo в рамках платформы GameBoy игры «Тетрис», но включала в себя также и множество других игр, которые добавлялись с течением времени. Консоль имела небольшой экранчик с игровым полем размера 10 х 20, представляющим из себя матрицу «пикселей». Справа от поля находилось табло с цифровой индикацией состояния текущей игры, рекордами и прочей дополнительной информацией. Самыми распространенными играми на BrickGame были: тетрис, танки, гонки, фроггер и змейка.

---

### Windows (MinGW)

```powershell
# Зависимости: Qt 6.9.1 (статическая сборка), MinGW 13.1.0, CMake, Ninja, PDCurses (для CLI).

# pre
$env:TMP="D:\tmp"; $env:TEMP="D:\tmp"; $env:PATH = "C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;c:\windows\system32;c:\windows"; cmake -S . -B build_static -G "Ninja" -DCMAKE_PREFIX_PATH="C:/Qt/6.9.1/static_mingw_64" -DCMAKE_BUILD_TYPE=Release -DCMAKE_LIBRARY_PATH="C:/Program Files (x86)/Windows Kits/10/Lib/10.0.19041.0/um/x64" -DQT_NO_PRIVATE_MODULE_WARNING=ON 2>&1

# Desktop (GUI)
ninja -C build_static appbrick_game_desktop_view

# Console (CLI)
ninja -C build_static appbrick_game_console_view
```

### Linux

```bash
# Зависимости
sudo apt install cmake ninja-build qt6-base-dev qt6-declarative-dev libqt6multimedia6 libncurses-dev

make
make run_desktop
make run_console

```
