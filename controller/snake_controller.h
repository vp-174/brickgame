#ifndef SNAKE_CONTROLLER_H
#define SNAKE_CONTROLLER_H

#include "../brick_game/snake/snake_model.h"

namespace vp {
    /**
    * @brief класс контроллера игры Змейка
    */
    class SnakeController {
    private:
        SnakeModel* snake_model = SnakeModel::GetInstance();

    public:
        void UserInput(UserAction action, bool hold) {
            if (!hold) {
                snake_model->UserInput(action);
            }
        }
        
        GameInfo UpdateCurrentState() { 
            return snake_model->GetGameInfo(); 
        }
        
        GameState GetGameState() {
            return snake_model->FsmStates();
        }
    };
}  // namespace vp

#endif // SNAKE_CONTROLLER_H