#ifndef TETRIS_CONTROLLER_H
#define TETRIS_CONTROLLER_H

#include "../brick_game/tetris/tetris_model.h"

namespace vp {
    /**
    * @brief класс контроллера игры Тетрис
    */
    class TetrisController {
    private:
        TetrisModel* tetris_model = TetrisModel::GetInstance();

    public:
        void UserInput(UserAction action, bool hold) {
            if (!hold) {
                tetris_model->UserInput(action);
            }
        }

        GameInfo UpdateCurrentState() { 
            return tetris_model->GetGameInfo(); 
        }

        GameInfo& getLinkScores() { 
            return tetris_model->getLinkGameInfo(); 
        }

        GameState GetGameState() { 
            return tetris_model->FsmStates(); 
        }

        FigureInfo GetFigureInfo() {
            return tetris_model->GetFigureInfo();
        }

        bool getCleanLine() {
            return tetris_model->CleanLine;
        }
    };
}  // namespace vp

#endif // TETRIS_CONTROLLER_H