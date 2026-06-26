#include "snake_model.h"

namespace vp {

    GameState SnakeModel::FsmStates() {
        ProcessState(this); // вызов общего метода обработки состояния
        return game_state;
    }

    void SnakeModel::StartState() {
        switch (action) {
            case UserAction::Start:
                game_state = GameState::SPAWN;
                break;
            case UserAction::Terminate:
                game_state = GameState::GAME_OVER;
                break;
            default:
                game_state = GameState::START;
                break;
        }
    }

    void SnakeModel::SpawnState() {
        AddAppleToField();
        UpdateField();
        game_state = GameState::MOVING;
    }

    void SnakeModel::MovingState() {
        if (action == UserAction::Pause || game_info.pause) {
            if (action == UserAction::Pause) {
                game_info.pause = !game_info.pause;
            }
            return;
        }

        int actionIndex = static_cast<int>(action);

        if (actionIndex >= 3 && actionIndex <= 6) { 	// проверка на действия Left, Right, Up, Down
            (this->*actionFunctions[actionIndex])(); 	// вызов соответствующей функции движения
            UpdateField();
        } else if (action == UserAction::Terminate) {
            Terminate();
        } else if (action == UserAction::Pause) {
            game_info.pause = !game_info.pause;
        }

        // проверка на смену состояния
        if (game_state != GameState::GAME_OVER) {
            if (IsShiftTime()) {
                game_state = GameState::SHIFTING;
            }
        }
    }

    void SnakeModel::ShiftingState() {
        game_state = GameState::MOVING;
        Moving();
    }

    void SnakeModel::AttachingState() {
        game_info.next[apple.X][apple.Y] = 0;

        Point new_segment = snake_info.body[snake_info.body.size()];

        snake_info.body.push_back(new_segment);

        ApplesToScore();
        UpdateField();

        game_state = GameState::SPAWN;
    }

    void SnakeModel::testAttachingState() {
        AttachingState();
    }

    void SnakeModel::SnakeInit() {
        game_info.level = 1;
        game_info.score = 0;
        game_info.speed = 1;
        game_info.high_score = 0;
        game_info.pause = 0;

        snake_info.body = {{4, 8}, {4, 9}, {4, 10}, {4, 11}};
        snake_info.direction = Direction::UP;

        game_info.field = std::vector<std::vector<int>>(MAX_X, std::vector<int>(MAX_Y, 0));
        game_info.next = std::vector<std::vector<int>>(MAX_X, std::vector<int>(MAX_Y, 0));

        std::ifstream high_score_file(snakePath);

        if (high_score_file.is_open()) {
            if (!(high_score_file >> game_info.high_score)) {
                game_info.high_score = 0;
            }
            high_score_file.close();
        }
    }

    void SnakeModel::GeneratedNextApple() {
        apple.X = GetRandPointX();
        apple.Y = GetRandPointY();

        if (game_info.field[apple.X][apple.Y] == 1) {
            GeneratedNextApple();
        }
    }

    int SnakeModel::GetRandPointX() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, 9);

        return dis(gen);
    }

    int SnakeModel::GetRandPointY() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, 19);

        return dis(gen);
    }

    void SnakeModel::AddAppleToField() {
        GeneratedNextApple();
        game_info.next[apple.X][apple.Y] = 1;
    }

    Point SnakeModel::GetNewHeadPoint() {
        Point current_point = snake_info.body[0];
        Point new_point;
        
        switch (snake_info.direction) {
            case Direction::UP:
                new_point.X = current_point.X;
                new_point.Y = current_point.Y - 1;
                break;
            case Direction::DOWN:
                new_point.X = current_point.X;
                new_point.Y = current_point.Y + 1;
                break;
            case Direction::LEFT:
                new_point.X = current_point.X - 1;
                new_point.Y = current_point.Y;
                break;
            case Direction::RIGHT:
                new_point.X = current_point.X + 1;
                new_point.Y = current_point.Y;
                break;
            default:
                break;
        }

        return new_point;
    }

    void SnakeModel::Moving() {
        Point new_head = GetNewHeadPoint();

        if (new_head.X < 0 || new_head.X > 9 || new_head.Y < 0 || new_head.Y > 19 ||
            game_info.field[new_head.X][new_head.Y] == 1) {
            game_state = GameState::GAME_OVER;

            return;
        }

        if (new_head == apple) {
            game_state = GameState::ATTACHING;
        }

        snake_info.body.insert(snake_info.body.begin(), new_head);
        snake_info.body.pop_back();
        
        UpdateField();
    }

    void SnakeModel::MoveLeft() {
        if (snake_info.direction != Direction::RIGHT) {
            snake_info.direction = Direction::LEFT;
            Moving();
        }
    }

    void SnakeModel::MoveRight() {
        if (snake_info.direction != Direction::LEFT) {
            snake_info.direction = Direction::RIGHT;
            Moving();
        }
    }

    void SnakeModel::MoveDown() {
        if (snake_info.direction != Direction::UP) {
            snake_info.direction = Direction::DOWN;
            Moving();
        }
    }

    void SnakeModel::MoveUp() {

        if (snake_info.direction != Direction::DOWN) {
            snake_info.direction = Direction::UP;
            Moving();
        }
    }

    void SnakeModel::testMoveUp() {
        MoveUp();
    }

    void SnakeModel::UpdateField() {
        ClearField();

        for (size_t i = 0; i < snake_info.body.size(); ++i) {
            game_info.field[snake_info.body[i].X][snake_info.body[i].Y] = 1;
        }
    }

    void SnakeModel::ClearField() {
        for (int x = 0; x < MAX_X; ++x) {
            for (int y = 0; y < MAX_Y; ++y) {
                game_info.field[x][y] = 0;
            }
        }
    }

    void SnakeModel::ApplesToScore() {
        game_info.score += 1;
        if (game_info.score >= 200) {
            game_state = GameState::GAME_OVER;
        }

        if (game_info.score > game_info.high_score) {
            game_info.high_score = game_info.score;

            std::ofstream highScore(snakePath);
                if (highScore.is_open()) {
                    highScore << game_info.high_score;
                    highScore.close();
                }
        }

        if (game_info.score / 5 > 9) {
            game_info.level = 10;
        } else {
            game_info.level = game_info.score / 5 + 1;
        }

        game_info.speed = game_info.level;
    }

    int SnakeModel::IsShiftTime() {
        static auto clock_start = std::chrono::steady_clock::now();
        auto clock_now = std::chrono::steady_clock::now();

        std::chrono::duration<double> elapsed_time = clock_now - clock_start;

        int shift_time = 0;
        if (elapsed_time.count() >= 1.5 / static_cast<double>(game_info.speed)) {
            clock_start = clock_now;
            shift_time = 1;
        }

        return shift_time;
    }

    SnakeModel *SnakeModel::GetInstance() {
        static SnakeModel instance;
        static bool initialized = false;

        if (!initialized) {
            instance.SnakeInit();
            initialized = true;
        }

        return &instance;
    }

    void SnakeModel::ResetGame() {
        SnakeInit();
        game_state = GameState::START;
        action = UserAction::NoAction;
    }

    GameInfo SnakeModel::GetGameInfo() { 
        return game_info; 
    }

    GameInfo& SnakeModel::getLinkGameInfo() { 
        return game_info; 
    }

    void SnakeModel::testApplesToScore() {
        ApplesToScore();
    }

    void SnakeModel::UserInput(UserAction act) { 
        action = act; 
    }

}  // namespace vp
