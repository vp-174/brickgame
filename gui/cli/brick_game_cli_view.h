#ifndef BRICK_GAME_CLI_VIEW_H
#define BRICK_GAME_CLI_VIEW_H

#include "../../controller/snake_controller.h"
#include "../../controller/tetris_controller.h"

namespace vp {

    class BrickGameCliView {
        private:
            TetrisController* tetris_controller = nullptr;
            SnakeController* snake_controller = nullptr;
            GameInfo game_info;
            GameState game_state;
            FigureInfo figure_info;

            int start_y = 0;
            int start_x = MAX_X + 15;

            void PrintField();
            void PrintNextFigure();
            void PrintServiceInfo();
            void PrintGameInfo();
            void PrintPauseBanner();
            void PrintGameOverBanner();
            void PrintMenu(int selected_option);
            UserAction GetAction(int action);
            void UpdateTetrisInfo();
            void UpdateSnakeInfo();
            void StartSelectedOption(int selected_option);
            void TetrisLoop();
            void SnakeLoop();

        public:
            ~BrickGameCliView() {
                delete tetris_controller;
                delete snake_controller;
            }

            void start_ncurses();
            void end_ncurses();
            void MenuLoop();
    };

}  // namespace vp

#endif  // BRICK_GAME_CLI_VIEW_H