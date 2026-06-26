#include "tests.h"
namespace vp {

    TEST(snake_fsm, START) {
        SnakeModel *snake_model = SnakeModel::GetInstance();
        GameState game_state;

        game_state = snake_model->FsmStates();

        EXPECT_EQ(game_state, GameState::START);

        snake_model->FsmStates();
    }

    TEST(snake_fsm, SPAWN) {
        SnakeModel *snake_model = SnakeModel::GetInstance();
        GameState game_state;

        snake_model->UserInput(UserAction::Start);

        game_state = snake_model->FsmStates();

        EXPECT_EQ(game_state, GameState::SPAWN);

        snake_model->FsmStates();
    }

    TEST(snake_fsm, SHIFTING) {
        SnakeModel *snake_model = SnakeModel::GetInstance();
        GameState game_state;

        while ((game_state = snake_model->FsmStates()) != GameState::SHIFTING) {
            snake_model->UserInput(UserAction::Down);
        }
        EXPECT_EQ(game_state, GameState::SHIFTING);
    }

    TEST(snake_fsm, MOVING) {
        SnakeModel *snake_model = SnakeModel::GetInstance();
        GameState game_state;
        GameInfo game_info;

        game_state = snake_model->FsmStates();

        EXPECT_EQ(game_state, GameState::MOVING);

        game_state = snake_model->FsmStates();

        snake_model->UserInput(UserAction::Left);

        snake_model->FsmStates();

        snake_model->UserInput(UserAction::Up);
        snake_model->UserInput(UserAction::Up);

        snake_model->FsmStates();

        snake_model->UserInput(UserAction::Right);
        snake_model->UserInput(UserAction::Right);
        snake_model->UserInput(UserAction::Right);

        snake_model->FsmStates();

        snake_model->UserInput(UserAction::Down);
        snake_model->UserInput(UserAction::Down);
        snake_model->UserInput(UserAction::Down);

        game_state = snake_model->FsmStates();

        EXPECT_EQ(game_state, GameState::GAME_OVER);

        snake_model->FsmStates();
    }

    TEST(snake_fsm, GAME_OVER) {
        SnakeModel *snake_model = SnakeModel::GetInstance();
        GameState game_state;

        snake_model->UserInput(UserAction::Terminate);

        game_state = snake_model->FsmStates();

        EXPECT_EQ(game_state, GameState::GAME_OVER);

        snake_model->FsmStates();
    }

    TEST(snake_info, PAUSE) {
        SnakeModel::GetInstance()->ResetGame();
        SnakeModel *snake_model = SnakeModel::GetInstance();
        GameState game_state;
        GameInfo game_info;

        snake_model->UserInput(UserAction::Start);

        game_state = snake_model->FsmStates();

        EXPECT_EQ(game_state, GameState::SPAWN);

        snake_model->FsmStates();

        snake_model->UserInput(UserAction::Pause);

        snake_model->FsmStates();

        game_info = snake_model->GetGameInfo();

        EXPECT_EQ(game_info.pause, 1);
    }

    //////////////////////////////////////////////////////////////

    TEST(SnakeModelTest, ApplesToScore) {
        SnakeModel* snake_model = SnakeModel::GetInstance();

        snake_model->UserInput(UserAction::Start); // начинаем игру
        snake_model->FsmStates(); // SPAWN

        // проверяем начальные значения
        EXPECT_EQ(snake_model->getLinkGameInfo().score, 0);
        EXPECT_EQ(snake_model->getLinkGameInfo().level, 1);
        EXPECT_EQ(snake_model->getLinkGameInfo().speed, 1);

        for (int i = 0; i < 199; ++i) {
            snake_model->testApplesToScore(); // поедаем яблоки
            snake_model->FsmStates(); // обновляем состояние
        }

        // проверяем, что счет увеличился до 199
        EXPECT_EQ(snake_model->getLinkGameInfo().score, 199);
        EXPECT_EQ(snake_model->getLinkGameInfo().level, 10); 
        EXPECT_EQ(snake_model->getLinkGameInfo().speed, 10); // скорость = уровню

        // съедаем 1 яблоко и проверяем, что игра не закончилась
        snake_model->testApplesToScore(); // поедание яблока
        snake_model->FsmStates(); // обновляем состояние

        EXPECT_EQ(snake_model->getLinkGameInfo().score, 200);

        GameState game_state = snake_model->FsmStates();
        EXPECT_EQ(game_state, GameState::GAME_OVER);

        EXPECT_EQ(snake_model->GetGameInfo().high_score, 200);
    }

    TEST(SnakeModelTest, AttachingState) {
        SnakeModel* snake_model = SnakeModel::GetInstance();

        snake_model->UserInput(UserAction::Start);
        snake_model->FsmStates(); // SPAWN

        // яблоко на позиции (5, 5)
        snake_model->GetApplePosition().X = 5;
        snake_model->GetApplePosition().Y = 5;

        // начальное положение змейки
        snake_model->GetSnakeHeadPosition().body.push_back(Point{5, 4});
        snake_model->GetSnakeHeadPosition().body.push_back(Point{5, 3});

        // яблоко на поле
        snake_model->getLinkGameInfo().field[5][5] = 1;

        snake_model->testMoveUp();

        // attach
        snake_model->testAttachingState();

        // яблоко удалено из поля
        EXPECT_EQ(snake_model->getLinkGameInfo().field[5][5], 0);

        snake_model->FsmStates();

        EXPECT_EQ(snake_model->GetSnakeHeadPosition().body.size(), 7);

        EXPECT_EQ(snake_model->GetSnakeHeadPosition().body.back().Y, 3);
    }

}  // namespace vp