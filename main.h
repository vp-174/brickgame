#ifndef MAIN_H
#define MAIN_H

#include <chrono>
#ifdef CLI
#include <ncurses.h>
#endif
#include <fstream>
#include <random>

#include <vector>
#include <stdexcept>

using namespace std;

/**
    * @brief описание основных макросов и объектов игры
    */
namespace vp {

    const int MAX_Y = 20;      // высота поля
    const int MAX_X = 10;      // ширина поля

    const int ESCAPE = 27;     // код клавиши ESC
    const int ENTER_KEY = 10;  // код клавиши ENTER

    const string tetrisPath = "./highscore_tetris.txt";
    const string snakePath = "./highscore_snake.txt";

    // cигналы от юзера, которые принимает игра
    enum class UserAction {
        Start, // = 0
        Pause,
        Terminate,
        Left,
        Right,
        Up,
        Down,
        Action,
        NoAction
    };

    // перечисление игр
    enum class GameType { 
        Tetris, // = 0 
        Snake, 
        None 
    };

    // перечисление состояний конечного автомата
    enum class GameState { 
        START,  // = 0
        SPAWN,
        MOVING,
        SHIFTING,
        ATTACHING,
        GAME_OVER
    };

    // структура для хранения состояния игры
    struct GameInfo {
        vector<vector<int>> field;   // основное поле
        vector<vector<int>> next;    // поле с фигурой/яблоком
        int score;                   // текущий счет
        int high_score;              // максимальный счет
        int level;                   // уровень
        int speed;                   // скорость
        int pause;                   // флаг паузы
    };

    // хранение фигуры
    struct FigureInfo {
        int Y;
        int X;
        int current_figure[4][4]; // текущая фигура // X, Y текущей
        int next_figure[4][4];    // следующая фигура
    };

    // перечисление типов фигур
    enum class FigureType { 
        I, // = 0
        J,         
        L,
        O,
        S,
        T,
        Z
    };

    // перечисление направлений движения змейки
    enum class Direction { 
        LEFT, // = 0
        RIGHT,
        UP,
        DOWN 
    };

    // хранение координат элементов змейки и яблока
    struct Point {
        int X;
        int Y;
        bool operator==(const Point& other) const {
            return (X == other.X) && (Y == other.Y);
        }
    };

    // хранение змейки и напраления ее движения
    struct SnakeInfo {
        vector<Point> body;
        Direction direction;
    };

}  // namespace vp

#endif // MAIN_H