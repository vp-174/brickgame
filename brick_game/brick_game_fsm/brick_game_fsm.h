#ifndef BRICK_GAME_FSM_H
#define BRICK_GAME_FSM_H

#include "../../main.h"
namespace vp {
    /**
    * @brief Абстрактный шаблонный класс для формализации логики игры по принципу конечного
    * автомата
    */
    template <typename ModelType>
    class BrickGameFsm {
    public:
        virtual ~BrickGameFsm() = default;

        using StateFunction = void (ModelType::*)(); // определение псевдонима для указателей на функции состояний

        StateFunction stateFunctions[6]; 			 // массив указателей

        inline BrickGameFsm() {
            // инициализация массива указателей на функции
            stateFunctions[0] = &ModelType::StartState;
            stateFunctions[1] = &ModelType::SpawnState;
            stateFunctions[2] = &ModelType::MovingState;
            stateFunctions[3] = &ModelType::ShiftingState;
            stateFunctions[4] = &ModelType::AttachingState;
            stateFunctions[5] = nullptr; // GAME_OVER
        }

        inline void ProcessState(ModelType* model) {
            if (model->game_state != GameState::GAME_OVER) {
                (model->*stateFunctions[static_cast<int>(model->game_state)])();
            }
        }

    protected:
        GameInfo game_info;                     	// основная информация об игре
        GameState game_state;                   	// состояние конечного автомата
        UserAction action = UserAction::NoAction;   // действие от юзера

        virtual GameState FsmStates() = 0; 		// виртуальный метод для определения 
                                                // состояний конечного автомата
        
        virtual void StartState() = 0; 			//  дял состояния START
        virtual void SpawnState() = 0; 			//  SPAWN
        virtual void MovingState() = 0; 		//  MOVING
        virtual void ShiftingState() = 0; 		//  SHIFTING
        virtual void AttachingState() = 0; 		// ATTACHING

        void Terminate() { 
            game_state = GameState::GAME_OVER;  // GAME_OVER
        }
    };
    
}  // namespace vp

#endif // BRICK_GAME_FSM_H