#include "tests.h"
namespace vp {

    TEST(tetris_fsm, START) {

        TetrisModel *tetris_model = TetrisModel::GetInstance();
        GameState game_state;

        game_state = tetris_model->FsmStates();

        EXPECT_EQ(game_state, GameState::START);

        tetris_model->FsmStates();
    }

    TEST(tetris_fsm, SPAWN) {
        TetrisModel *tetris_model = TetrisModel::GetInstance();
        GameState game_state;

        tetris_model->UserInput(UserAction::Start);

        game_state = tetris_model->FsmStates();

        EXPECT_EQ(game_state, GameState::SPAWN);

        tetris_model->FsmStates();
    }

    TEST(tetris_fsm, SHIFTING) {
        TetrisModel *tetris_model = TetrisModel::GetInstance();
        GameState game_state;

        while ((game_state = tetris_model->FsmStates()) != GameState::SHIFTING) {

            tetris_model->UserInput(UserAction::Right);

        }

        EXPECT_EQ(game_state, GameState::SHIFTING);
    }

    TEST(tetris_fsm, ATTACHING) {
        TetrisModel *tetris_model = TetrisModel::GetInstance();
        GameState game_state;

        while ((game_state = tetris_model->FsmStates()) != GameState::ATTACHING) {

            tetris_model->UserInput(UserAction::Down);

        }

        EXPECT_EQ(game_state, GameState::ATTACHING);
    }

    TEST(tetris_fsm, MOVING) {
        TetrisModel *tetris_model = TetrisModel::GetInstance();
        GameState game_state;
        GameInfo game_info;

        game_state = tetris_model->FsmStates();

        tetris_model->UserInput(UserAction::Left);

        tetris_model->FsmStates();

        tetris_model->UserInput(UserAction::Up);

        tetris_model->FsmStates();

        tetris_model->UserInput(UserAction::Right);

        tetris_model->FsmStates();

        tetris_model->UserInput(UserAction::Down);

        game_state = tetris_model->FsmStates();

        EXPECT_EQ(game_state, GameState::MOVING);

        tetris_model->FsmStates();
    }

    TEST(tetris_info, PAUSE) {
        TetrisModel::GetInstance()->ResetGame();
        TetrisModel *tetris_model = TetrisModel::GetInstance();

        GameState game_state;
        GameInfo game_info;

        tetris_model->UserInput(UserAction::Start);

        game_state = tetris_model->FsmStates();

        EXPECT_EQ(game_state, GameState::SPAWN);

        game_state = tetris_model->FsmStates();

        tetris_model->UserInput(UserAction::Pause);

        game_state = tetris_model->FsmStates();

        game_info = tetris_model->GetGameInfo();

        EXPECT_EQ(game_info.pause, 1);

        tetris_model->FsmStates();
    }

    TEST(tetris_fsm, TERMINATE) {
        TetrisModel *tetris_model = TetrisModel::GetInstance();
        GameState game_state;

        game_state = tetris_model->FsmStates();

        tetris_model->UserInput(UserAction::Start);

        game_state = tetris_model->FsmStates();

        tetris_model->UserInput(UserAction::Terminate);

        game_state = tetris_model->FsmStates();

        EXPECT_EQ(game_state, GameState::GAME_OVER);

        tetris_model->FsmStates();
    }

    TEST(tetris_fsm, GAME_OVER) {
        TetrisModel *tetris_model = TetrisModel::GetInstance();
        GameState game_state;

        tetris_model->UserInput(UserAction::Terminate);

        game_state = tetris_model->FsmStates();

        EXPECT_EQ(game_state, GameState::GAME_OVER);

        tetris_model->FsmStates();
    }



    TEST(tetris_collision, Collision_Left_wall) {
        TetrisModel *tetris_model = TetrisModel::GetInstance();

        tetris_model->UserInput(UserAction::Start);
        tetris_model->FsmStates(); // SPAWN

        // Двигаем фигуру влево до стены
        for (int i = 0; i < 5; ++i) {
            tetris_model->UserInput(UserAction::Left);
            tetris_model->FsmStates(); // обновляем состояние
        }

        FigureInfo figure_info = tetris_model->GetFigureInfo();
        cout << "X = " << figure_info.X << "Y = " << figure_info.Y << endl;
        EXPECT_GE(figure_info.X, 0); // X не меньше 0
    }

    TEST(tetris_collision, collision_right_wall) {
        TetrisModel *tetris_model = TetrisModel::GetInstance();
        FigureInfo figure_info = tetris_model->GetFigureInfo();

        tetris_model->UserInput(UserAction::Start);
        tetris_model->FsmStates(); // SPAWN

        // Двигаем фигуру вправо до стены
        for (int i = 0; i < 12; ++i) {
            tetris_model->UserInput(UserAction::Right);
            tetris_model->FsmStates(); // обновляем состояние
        }

        figure_info = tetris_model->GetFigureInfo();
        // cout << "X = " << figure_info.X << "Y = " << figure_info.Y << endl;
        EXPECT_LT(figure_info.X, 9); // X не больше 9
    }



    TEST(TetrisModelTest, CheckLines_noFullLines) {
        TetrisModel* tetris_model = TetrisModel::GetInstance();

        tetris_model->UserInput(UserAction::Start);
        tetris_model->FsmStates(); // SPAWN

        EXPECT_EQ(tetris_model->testCheckLines(), 0); // нет заполненных линий
    }

    TEST(TetrisModelTest, CheckLines_FullLine) {
        TetrisModel* tetris_model = TetrisModel::GetInstance();

        tetris_model->UserInput(UserAction::Start);
        tetris_model->FsmStates(); // SPAWN

        // заполняем одну линию
        for (int x = 0; x < MAX_X; ++x) {
            tetris_model->getLinkGameInfo().field[x][0] = 1;
        }

        EXPECT_EQ(tetris_model->testCheckLines(), 1); // одна заполненная линия
    }

    TEST(TetrisModelTest, CheckLines_multipleFullLines) {
        TetrisModel* tetris_model = TetrisModel::GetInstance();

        tetris_model->UserInput(UserAction::Start);
        tetris_model->FsmStates(); // SPAWN

        // заполняем две линии
        for (int x = 0; x < MAX_X; ++x) {
            tetris_model->getLinkGameInfo().field[x][0] = 1;
            tetris_model->getLinkGameInfo().field[x][1] = 1;
        }

        EXPECT_EQ(tetris_model->testCheckLines(), 2); // две заполненные линии
    }

    TEST(TetrisModelTest, checkAttaching_noCollision) {
        TetrisModel* tetris_model = TetrisModel::GetInstance();

        tetris_model->UserInput(UserAction::Start);
        tetris_model->FsmStates(); // Переход в состояние SPAWN

        // фигура в свободное место
        tetris_model->getLinkFigureInfo().X = 4;
        tetris_model->getLinkFigureInfo().Y = 0;

        // Проверяем возможность прикрепления
        EXPECT_EQ(tetris_model->testCheckAttaching(), 0); // прикрепления нет
    }

    TEST(TetrisModelTest, checkAttaching_BottomBoundary) {
        TetrisModel* tetris_model = TetrisModel::GetInstance();

        tetris_model->UserInput(UserAction::Start);
        tetris_model->FsmStates(); // SPAWN

        // фигура на нижней границе
        tetris_model->getLinkFigureInfo().X = 4;
        tetris_model->getLinkFigureInfo().Y = 19;

        EXPECT_EQ(tetris_model->testCheckAttaching(), 1); // коллизия с нижней границей
    }

    TEST(TetrisModelTest, Rotate_01) {
        TetrisModel* tetris_model = TetrisModel::GetInstance();

        tetris_model->UserInput(UserAction::Start);
        tetris_model->FsmStates(); // SPAWN

        // текущее состояние фигуры
        int original_figure[4][4] = {
            {1, 0, 0, 0},
            {1, 1, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        };

        // устанавливаем фигуру в модель
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                tetris_model->getLinkFigureInfo().current_figure[i][j] = original_figure[i][j];
            }
        }

        // вращаем фигуру
        tetris_model->testRotate();

        int expected_rotated_figure[4][4] = {
            {0, 1, 1, 0},
            {0, 1, 0, 0},
            {0, 1, 0, 0},
            {0, 0, 0, 0}
        };

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                // cout << tetris_model->getLinkFigureInfo().current_figure[i][j] << endl;
                EXPECT_EQ(tetris_model->getLinkFigureInfo().current_figure[i][j], expected_rotated_figure[i][j]);
            }
        }
    }

    TEST(TetrisModelTest, Rotate_02) {
        TetrisModel* tetris_model = TetrisModel::GetInstance();

        tetris_model->UserInput(UserAction::Start);
        tetris_model->FsmStates(); // SPAWN

        // текущее состояние фигуры
        int original_figure[4][4] = {
            {0, 1, 0, 0},
            {1, 1, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        };

        // устанавливаем фигуру в модель
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                tetris_model->getLinkFigureInfo().current_figure[i][j] = original_figure[i][j];
            }
        }

        // вращаем фигуру
        tetris_model->testRotate();

        int expected_rotated_figure[4][4] = {
            {0, 1, 0, 0},
            {0, 1, 1, 0},
            {0, 1, 0, 0},
            {0, 0, 0, 0}
        };

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                // cout << tetris_model->getLinkFigureInfo().current_figure[i][j] << endl;
                EXPECT_EQ(tetris_model->getLinkFigureInfo().current_figure[i][j], expected_rotated_figure[i][j]);
            }
        }
    }

    TEST(TetrisModelTest, Rotate_03) {
        TetrisModel* tetris_model = TetrisModel::GetInstance();

        tetris_model->UserInput(UserAction::Start);
        tetris_model->FsmStates(); // Переход в состояние SPAWN

        // текущее состояние фигуры
        int original_figure[4][4] = {
            {0, 1, 0, 0},
            {0, 1, 0, 0},
            {0, 1, 0, 0},
            {0, 1, 0, 0}
        };

        // устанавливаем фигуру в модель
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                tetris_model->getLinkFigureInfo().current_figure[i][j] = original_figure[i][j];
            }
        }

        // вращаем фигуру
        tetris_model->testRotate();

        int expected_rotated_figure[4][4] = {
            {0, 0, 0, 0},
            {1, 1, 1, 1},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        };

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                // cout << tetris_model->getLinkFigureInfo().current_figure[i][j] << endl;
                EXPECT_EQ(tetris_model->getLinkFigureInfo().current_figure[i][j], expected_rotated_figure[i][j]);
            }
        }
    }

    TEST(TetrisModelTest, testLinesToScore) {
        TetrisModel* tetris_model = TetrisModel::GetInstance();

        tetris_model->getLinkGameInfo().score = 0;

        tetris_model->testLinesToScore(1);
        EXPECT_EQ(tetris_model->getLinkGameInfo().score, 100);

        tetris_model->testLinesToScore(2);
        EXPECT_EQ(tetris_model->getLinkGameInfo().score, 400); // 100 + 300

        tetris_model->testLinesToScore(3);
        EXPECT_EQ(tetris_model->getLinkGameInfo().score, 1100); // 400 + 700

        tetris_model->testLinesToScore(4);
        EXPECT_EQ(tetris_model->getLinkGameInfo().score, 2600); // 1100 + 1500
    }

}  // namespace vp
