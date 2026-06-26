#include "brick_game_cli_view.h"

namespace vp {

    void BrickGameCliView::PrintField() {
        for (int x = 0; x < MAX_X; x++) {

            for (int y = 0; y < MAX_Y; y++) {
                attron(COLOR_PAIR(1));

                if (game_info.field[x][y] == 1) {
                    mvaddch(y + 1, x * 2 + 1, '[');
                    mvaddch(y + 1, x * 2 + 2, ']');
                } else {
                    mvaddch(y + 1, x * 2 + 1, ' ');
                    mvaddch(y + 1, x * 2 + 2, ' ');
                }

                attroff(COLOR_PAIR(1));
            }
        }

        for (int x = 0; x < MAX_X; x++) {

            for (int y = 0; y < MAX_Y; y++) {
                attron(COLOR_PAIR(2));

                if (game_info.next[x][y]) {
                    mvaddch(y + 1, x * 2 + 1, '[');
                    mvaddch(y + 1, x * 2 + 2, ']');
                }

                attroff(COLOR_PAIR(2));
            }
        }
    }

    void BrickGameCliView::PrintNextFigure() {
        for (int i = 0; i < 4; ++i) {

            for (int j = 0; j < 4; ++j) {
                mvprintw(i + 9, j * 2 + 28, " ");
                mvprintw(i + 9, j * 2 + 29, " ");
            }
        }

        attron(COLOR_PAIR(2));

        for (int i = 0; i < 4; ++i) {
            
            for (int j = 0; j < 4; ++j) {
                if (figure_info.next_figure[i][j] == 1) {
                    mvaddch(i + 9, j * 2 + 28, '[');
                    mvaddch(i + 9, j * 2 + 29, ']');
                }
            }
        }

        attroff(COLOR_PAIR(2));
    }

    void BrickGameCliView::PrintServiceInfo() {
        // рамка
        for (int i = 0; i <= 21; ++i) {

            mvprintw(i, 0, "|");
            mvprintw(i, 21, "|");
            mvprintw(0, i, "-");
            mvprintw(21, i, "-");

            if (i == 0 || i == 21) {
                mvprintw(i, i, "+");
                mvprintw(i, 0, "+");
                mvprintw(0, i, "+");
            }
        }

        // панель справа
        mvprintw(start_y + 1, start_x, "SCORE");
        mvprintw(start_y + 4, start_x, "HI-SCORE");
        mvprintw(start_y + 7, start_x, "NEXT");
        mvprintw(start_y + 14, start_x, "LEVEL");
        mvprintw(start_y + 17, start_x, "SPEED");

        mvaddstr(start_y + 1, start_x + 15, "CONTROL:");
        mvaddstr(start_y + 2, start_x + 15, "ESC - Quit");
        mvaddstr(start_y + 3, start_x + 15, "P - Pause");
        mvaddstr(start_y + 4, start_x + 15, "ArrowUp - Rotate");
        mvaddstr(start_y + 5, start_x + 15, "ArrowLeft - Left");
        mvaddstr(start_y + 6, start_x + 15, "ArrowRight - Right");
        mvaddstr(start_y + 7, start_x + 15, "ArrowDown - Down");
        mvaddstr(start_y + 8, start_x + 15, "S - Start");
    }

    void BrickGameCliView::PrintGameInfo() {
        mvprintw(start_y + 2, start_x, "%07d", game_info.score);
        mvprintw(start_y + 5, start_x, "%07d", game_info.high_score);
        mvprintw(start_y + 15, start_x, "%02d", game_info.level);
        mvprintw(start_y + 18, start_x, "%02d", game_info.speed);
    }

    void BrickGameCliView::PrintPauseBanner() {
        attron(COLOR_PAIR(1));

        mvaddstr(start_y + (MAX_Y / 2) - 1, (MAX_X / 2) - 2, "    Press \'P\'    ");
        mvaddstr(start_y + (MAX_Y / 2), (MAX_X / 2) - 2, "   to continue  ");
        attroff(COLOR_PAIR(1));
    }

    void BrickGameCliView::PrintGameOverBanner() {
        attron(COLOR_PAIR(3));

        mvprintw(6, 3, "                ");
        mvprintw(7, 3, "   GAME OVER    ");
        mvprintw(8, 3, "                ");
        mvprintw(9, 3, "   Level: %02d    ", game_info.level);
        mvprintw(10, 3, "                ");
        mvprintw(11, 3, "  Score: %05d  ", game_info.score);
        mvprintw(12, 3, "                ");
        mvprintw(13, 3, " HiScore: %05d ", game_info.high_score);
        mvprintw(14, 3, "                ");

        attroff(COLOR_PAIR(3));

        refresh();
        napms(3500);
    }

    void BrickGameCliView::PrintMenu(int selected_option) {
        mvprintw(6, 4, "    Tetris");
        mvprintw(8, 4, "    Snake");
        mvprintw(10, 4, "    EXIT");

        attron(COLOR_PAIR(1));

        switch (selected_option) {
            case 0:
                mvprintw(6, 4, ">>");
                break;
            case 1:
                mvprintw(8, 4, ">>");
                break;
            case 2:
                mvprintw(10, 4, ">>");
                break;
            default:
                break;
        }

        attroff(COLOR_PAIR(1));
    }

    UserAction BrickGameCliView::GetAction(int action) {

        UserAction user_action = UserAction::NoAction;
        
        if (action == KEY_UP) {
            user_action = UserAction::Up;
        } else if (action == KEY_DOWN) {
            user_action = UserAction::Down;
        } else if (action == KEY_LEFT) {
            user_action = UserAction::Left;
        } else if (action == KEY_RIGHT) {
            user_action = UserAction::Right; 
        } else if (action == ESCAPE) {
            user_action = UserAction::Terminate;
        } else if (action == ENTER_KEY) {
            user_action = UserAction::Action;
        } else if (toupper(action) == 'I') {  // тест
            GameInfo& test1 = tetris_controller->getLinkScores();
            test1.score += 1500;
        } else if (toupper(action) == 'O') {  // тест
            GameInfo& test2 = tetris_controller->getLinkScores();
            test2.score = 0;
        } else if (toupper(action) == 'P') {
            user_action = UserAction::Pause;
        } else if (toupper(action) == 'S') {
            user_action = UserAction::Start;
        }

        return user_action;
    }

    void BrickGameCliView::UpdateTetrisInfo() {
        game_state = tetris_controller->GetGameState();
        game_info = tetris_controller->UpdateCurrentState();
        figure_info = tetris_controller->GetFigureInfo();
    }

    void BrickGameCliView::UpdateSnakeInfo() {
        game_state = snake_controller->GetGameState();
        game_info = snake_controller->UpdateCurrentState();
    }

    void BrickGameCliView::start_ncurses() {
        srand(static_cast<unsigned int>(time(nullptr)));

        initscr();
        start_color();

        init_pair(1, COLOR_GREEN, COLOR_BLACK);
        init_pair(2, COLOR_BLUE, COLOR_BLACK);
        init_pair(3, COLOR_WHITE, COLOR_RED);
        init_pair(4, COLOR_WHITE, COLOR_GREEN);

        keypad(stdscr, true);
        cbreak();
        noecho();
        curs_set(0);
        nodelay(stdscr, true);
    }

    void BrickGameCliView::end_ncurses() {
        delwin(stdscr);
        endwin();
    }

    void BrickGameCliView::TetrisLoop() {
        int exit = 1;
        nodelay(stdscr, true);

        tetris_controller = new TetrisController();

        UpdateTetrisInfo();

        game_state = GameState::START;
        
        while (exit) {
            switch (game_state) {
            case GameState::START:
                PrintField();
                PrintServiceInfo();
                tetris_controller->UserInput(GetAction(getch()), false);
                game_state = tetris_controller->GetGameState();
                break;
            case GameState::SPAWN:
                PrintField();
                tetris_controller->UserInput(GetAction(getch()), false);
                game_state = tetris_controller->GetGameState();
                figure_info = tetris_controller->GetFigureInfo();
                PrintNextFigure();
                PrintGameInfo();
                break;
            case GameState::MOVING:
                if (game_info.pause) PrintPauseBanner();
                PrintGameInfo();
                tetris_controller->UserInput(GetAction(getch()), false);
                UpdateTetrisInfo();
                PrintField();
                break;
            case GameState::SHIFTING:
                UpdateTetrisInfo();
                tetris_controller->UserInput(GetAction(getch()), false);
                PrintField();
                break;
            case GameState::ATTACHING:
                UpdateTetrisInfo();
                tetris_controller->UserInput(GetAction(getch()), false);
                PrintField();
                PrintGameInfo();
                break;
            case GameState::GAME_OVER:
                game_state = tetris_controller->GetGameState();
                PrintGameOverBanner();
                exit = 0;
                break;
            default:
                break;
            }
        }

        clear();
    }

    void BrickGameCliView::SnakeLoop() {
        int exit = 1;
        nodelay(stdscr, true);

        snake_controller = new SnakeController();

        UpdateSnakeInfo();

        game_state = GameState::START;

        while (exit) {
            switch (game_state) {
            case GameState::START:
                PrintField();
                PrintServiceInfo();
                snake_controller->UserInput(GetAction(getch()), false);
                game_state = snake_controller->GetGameState();
                break;
            case GameState::SPAWN:
                PrintField();
                game_state = snake_controller->GetGameState();
                PrintGameInfo();
                break;
            case GameState::MOVING:
                if (game_info.pause) PrintPauseBanner();
                PrintGameInfo();
                snake_controller->UserInput(GetAction(getch()), false);
                UpdateSnakeInfo();
                PrintField();
                break;
            case GameState::SHIFTING:
                UpdateSnakeInfo();
                PrintField();
                break;
            case GameState::ATTACHING:
                UpdateSnakeInfo();
                PrintField();
                PrintGameInfo();
                break;
            case GameState::GAME_OVER:
                game_state = snake_controller->GetGameState();
                PrintGameOverBanner();
                exit = 0;
                break;
            default:
                break;
            }
        }

        clear();
    }

    void BrickGameCliView::MenuLoop() {

        int selected_option = 0;

        while (1) {
            nodelay(stdscr, false);
            PrintMenu(selected_option);

            refresh();

            UserAction action = GetAction(getch());

            if (action == UserAction::Down && selected_option < 2) {
                selected_option++;
            }

            if (action == UserAction::Up && selected_option > 0) {
                selected_option--;
            }

            if (action == UserAction::Action && selected_option != 2) {
                StartSelectedOption(selected_option);
            }

            if (selected_option == 2 && action == UserAction::Action) {
                break;
            }
        }
    }

    void BrickGameCliView::StartSelectedOption(int selected_option) {
        switch (selected_option) {
            case 0:
                TetrisLoop();
                break;
            case 1:
                SnakeLoop();
                break;
            default:
                break;
        }
    }

}  // namespace vp
