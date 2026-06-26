#ifndef SNAKE_MODEL_H
#define SNAKE_MODEL_H

#include "../brick_game_fsm/brick_game_fsm.h"

namespace vp {
    /**
    * @brief класс модели игры Змейка
    */
    class SnakeModel : public BrickGameFsm<SnakeModel> {
    private:
        SnakeInfo snake_info;                   		// информация о змейке
        Point apple;                            		// информация о яблоке

        using ActionFunction = void (SnakeModel::*)(); 	// определение псевдонима функции

        ActionFunction actionFunctions[9] = { // массив указателей на функции
            nullptr,                     // Start
            nullptr,                     // Pause
            &SnakeModel::Terminate,      // Terminate
            &SnakeModel::MoveLeft,       // Left
            &SnakeModel::MoveRight,      // Right
            &SnakeModel::MoveUp,         // Up
            &SnakeModel::MoveDown,       // Down
            nullptr,                     // Action
            nullptr                      // NoAction
        };

        SnakeModel() = default;           // конструктор по умолчанию
        void SnakeInit();                 // ининциализация Змейки
        void GeneratedNextApple();        // новое яблоко

        int GetRandPointX();      // случайная координата по X
        int GetRandPointY();      // случайная координата по Y

        void AddAppleToField();   // добавление яблока на поле

        Point GetNewHeadPoint();  // получение нового положения головы змейки

        void Moving();        // движение змейки
        void MoveLeft();      // влево
        void MoveRight();     // вправо
        void MoveDown();      // вниз
        void MoveUp();        // вверх

        void UpdateField();   // обновление поля
        void ClearField();    // очистка поля

        void ApplesToScore(); // изменение счета при поедании яблока

        int IsShiftTime();    // проверка наступления времени сдвига змейки

        // void Terminate();     // завершение игры

    public:
        void StartState() override;       // start
        void SpawnState() override;       // spawn
        void MovingState() override;      // moving
        void ShiftingState() override;    // shifting
        void AttachingState() override;   // attaching

        SnakeModel(const SnakeModel&) = delete; // удаление конструктора копирования

        void ResetGame();  // переинициализация игры (для тестов)

        static SnakeModel* GetInstance();  // статический метод получения единственного экземпляра класса

        GameState FsmStates() override;    // реализация виртуального метода базового класса для 
                                            // определения состояний конечного автомата

        GameInfo GetGameInfo();            // получениe основной информации об игре
        GameInfo& getLinkGameInfo();	   // ссылка на текущую информацию

        void UserInput(UserAction act);    // обработка сигналов поступающих от юзера

        void testApplesToScore();
        void testAttachingState();
        void testMoveUp();

        // Публичные методы для получения информации о яблоке и голове змейки
        Point& GetApplePosition() { return apple; } // Получение позиции яблока
        SnakeInfo& GetSnakeHeadPosition() { return snake_info; } // Получение позиции головы змейки
    };

}  // namespace vp

#endif // VP_SNAKE_MODEL_H
