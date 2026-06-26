#ifndef TETRIS_MODEL_H
#define TETRIS_MODEL_H

#include "../brick_game_fsm/brick_game_fsm.h"

namespace vp {

    /**
    * @brief класс модели игры Тетрис
    */
    class TetrisModel : public BrickGameFsm<TetrisModel> {
    private:
        FigureInfo figure;                      	// информация о текущей и следующей фигурах

        using ActionFunction = void (TetrisModel::*)(); // определение псевдонима функции

        ActionFunction actionFunctions[9] = { // массив указателей на функции
            nullptr,                     // Start
            nullptr,                     // Pause
            &TetrisModel::Terminate,     // Terminate
            &TetrisModel::MoveLeft,      // Left
            &TetrisModel::MoveRight,     // Right
            &TetrisModel::Rotate,        // Rotate
            &TetrisModel::MoveDown,      // Down
            nullptr,                     // Action
            nullptr                      // NoAction
        };

        TetrisModel() = default;        // конструктор по умолчанию

        ~TetrisModel() = default;

        void TetrisInit();              // инициализация Тетриса
        void GeneratedNextFigure();     // следующая фигура
        int* GetFigureType(FigureType figure_type); // получение типа фигуры
        int GetRandNumberFigures();     // генерация случайного числа
        void AddFigureToField();        // добавление фигуры на поле

        void Rotate();      // вращение
        void MoveLeft();    // влево
        void MoveRight();   // вправо
        void MoveDown();    // вниз

        int CheckXCollision();  // проверка на коллизии по Х
        int CheckYCollision();  // проверка на коллизии по Y
        int CheckLines();       // проверка на заполненные линии
        int CheckAttaching();   // проверка на соединение фигуры с полем или др. фигурой

        void UpdateField();     // обновление поля
        void ClearNext();       // очистка поля next
        void SaveFigure();      // сохранение текущей фигуры в поле
        void LinesToScore(int lines); // подсчет очков в зависимости от заполненных линий
        int IsShiftTime();      // проверка наступления времени сдвига фигуры вниз
        int CanSpawn();         // проверка возможности породить новую фигуру

    public:
        void StartState() override;     // start
        void SpawnState() override;     // spawn
        void MovingState() override;    // moving
        void ShiftingState() override;  // shifting
        void AttachingState() override; // attaching

        TetrisModel(const TetrisModel&) = delete; // удаление конструктора копирования

        bool CleanLine = 0; 	// флаг очистки линии

        void ResetGame();  // переинициализация игры (для тестов)

        static TetrisModel* GetInstance(); // статический метод получения единственного экземпляра класса

        GameState FsmStates() override;     // реализация виртуального метода базового класса для 
                                            // определения состояний конечного автомата

        GameInfo GetGameInfo();             // получениe основной информации об игре
        GameInfo& getLinkGameInfo();	    // ссылка на текущую информацию

        FigureInfo GetFigureInfo();         // получение информации о текущей и следующей фигурах
        
        void UserInput(UserAction act);     // обработка сигналов поступающих от юзера

        //= методы для работы с тестами 
        FigureInfo& getLinkFigureInfo();	// ссылка на текущую фигуру
        int testCheckLines();				// дупликаты для работы с приватными методами
        int testCheckAttaching();
        void testRotate();			
        void testLinesToScore(int lines);	
        //=/
    };

}  // namespace vp

#endif // TETRIS_MODEL_H
