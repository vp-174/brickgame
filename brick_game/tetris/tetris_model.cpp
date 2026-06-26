#include "tetris_model.h"

namespace vp {

    GameState TetrisModel::FsmStates() {
        ProcessState(this); // вызов общего метода обработки состояния
        return game_state;
    }

    void TetrisModel::StartState() {
        switch (action) {
            case UserAction::Start:
                GeneratedNextFigure();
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

    void TetrisModel::SpawnState() {
        if (!CanSpawn()) {
            AddFigureToField();
            UpdateField();

            game_state = GameState::MOVING;
        } else {
            game_state = GameState::GAME_OVER;
        }
    }

    void TetrisModel::MovingState() {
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

    void TetrisModel::ShiftingState() {
        if (CheckAttaching()) {
            game_state = GameState::ATTACHING;
        } else {
            MoveDown();
            UpdateField();

            game_state = GameState::MOVING;
        }
    }

    void TetrisModel::AttachingState() {
        SaveFigure();
        LinesToScore(CheckLines());

        game_state = GameState::SPAWN;
    }

    void TetrisModel::TetrisInit() {
        game_info.level = 1;
        game_info.score = 0;
        game_info.speed = 1;
        game_info.high_score = 0;
        game_info.pause = 0;

        game_info.field = std::vector<std::vector<int>>(MAX_X, std::vector<int>(MAX_Y, 0));
        game_info.next = std::vector<std::vector<int>>(MAX_X, std::vector<int>(MAX_Y, 0));

        std::ifstream high_score_file(tetrisPath);

        if (high_score_file.is_open()) {
            if (!(high_score_file >> game_info.high_score)) {
                game_info.high_score = 0;
            }
            high_score_file.close();
        }
    }

    void TetrisModel::GeneratedNextFigure() {
        FigureType figureType = static_cast<FigureType>(GetRandNumberFigures());
        int *figurePointer = GetFigureType(figureType);

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                int value = *(figurePointer + i * 4 + j);
                figure.next_figure[i][j] = value;
            }
        }
    }

    int *TetrisModel::GetFigureType(FigureType figure_type) {

        static int i_type[4][4] = {
            {0, 1, 0, 0}, 
            {0, 1, 0, 0}, 
            {0, 1, 0, 0}, 
            {0, 1, 0, 0}};

        static int j_type[4][4] = {
            {1, 0, 0, 0}, 
            {1, 1, 1, 0}, 
            {0, 0, 0, 0}, 
            {0, 0, 0, 0}};

        static int l_type[4][4] = {
            {0, 0, 1, 0}, 
            {1, 1, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}};

        static int o_type[4][4] = {
            {0, 1, 1, 0},
            {0, 1, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}};

        static int s_type[4][4] = {
            {0, 1, 1, 0},
            {1, 1, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}};

        static int t_type[4][4] = {
            {0, 1, 0, 0},
            {1, 1, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}};

        static int z_type[4][4] = {
            {1, 1, 0, 0},
            {0, 1, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}};

        switch (figure_type) {
            case FigureType::I:
                return (int *)i_type;
                break;
            case FigureType::J:
                return (int *)j_type;
                break;
            case FigureType::L:
                return (int *)l_type;
                break;
            case FigureType::O:
                return (int *)o_type;
                break;
            case FigureType::S:
                return (int *)s_type;
                break;
            case FigureType::T:
                return (int *)t_type;
                break;
            case FigureType::Z:
                return (int *)z_type;
                break;
            default:
                return nullptr;
        }
    }

    int TetrisModel::GetRandNumberFigures() {
        int min = 0;
        int max = 6;
        int random_value = rand() % (max - min + 1) + min;

        random_value %= 10;

        return random_value;
    }

    void TetrisModel::AddFigureToField() {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                figure.current_figure[i][j] = figure.next_figure[i][j];
            }
        }

        figure.X = 4;
        figure.Y = 0;

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                int value = figure.current_figure[i][j];
                game_info.next[figure.X + j][figure.Y + i] = value;
            }
        }

        GeneratedNextFigure();
    }

    void TetrisModel::Rotate() {
        int tempo[4][4];

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                tempo[i][j] = figure.current_figure[i][j];
            }
        }

        if ((figure.current_figure[0][1] == 1 && figure.current_figure[0][2] == 1) &&
            (figure.current_figure[1][1] == 1 && figure.current_figure[1][2] == 1)) {
                return;
            }

        if (figure.current_figure[3][1] == 1 || figure.current_figure[3][2] == 1 ||
            figure.current_figure[1][3] == 1 || figure.current_figure[2][3] == 1) {

            for (int i = 0; i < 4; i++) {
                for (int j = i + 1; j < 4; j++) {
                    int temp = figure.current_figure[i][j];
                    figure.current_figure[i][j] = figure.current_figure[j][i];
                    figure.current_figure[j][i] = temp;
                }
            }
        } else {
            int temp[3][3];

            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    temp[i][j] = figure.current_figure[i][j];
                }
            }

            figure.current_figure[0][0] = temp[2][0];
            figure.current_figure[0][1] = temp[1][0];
            figure.current_figure[0][2] = temp[0][0];
            figure.current_figure[1][0] = temp[2][1];
            figure.current_figure[1][2] = temp[0][1];
            figure.current_figure[2][0] = temp[2][2];
            figure.current_figure[2][1] = temp[1][2];
            figure.current_figure[2][2] = temp[0][2];
        }

        if (CheckXCollision()) {
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    figure.current_figure[i][j] = tempo[i][j];
                }
            }
        }
    }

    void TetrisModel::MoveLeft() {
        figure.X--;

        if (CheckXCollision()) {
            figure.X++;
        }
    }

    void TetrisModel::MoveRight() {
        figure.X++;

        if (CheckXCollision()) {
            figure.X--;
        }
    }

    void TetrisModel::MoveDown() {

        figure.Y++;

        if (CheckYCollision()) {
            figure.Y--;
            game_state = GameState::ATTACHING;
        }
    }

    int TetrisModel::CheckXCollision() {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                if (figure.current_figure[i][j] == 1) {
                    int x = figure.X + j;
                    int y = figure.Y + i;
                    // проверка выхода за границы
                    if (x < 0 || x >= MAX_X) {
                        return 1; // коллизия с границей
                    }

                    // проверка коллизии с уже установленными фигурами
                    if (y >= 0 && y < MAX_Y && game_info.field[x][y] == 1) {
                        return 1; // коллизия с другой фигурой
                    }
                }
            }
        }
        return 0; // нет коллизий
    }

    int TetrisModel::CheckYCollision() {

        int collision = 0;

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                
                if (figure.current_figure[i][j] == 1) {
                    int x = figure.X + j;
                    int y = figure.Y + i;

                    if (game_info.field[x][y] == 1) {
                        collision = 1;
                    }

                    if (y >= 20) {
                        return 1;
                    }
                }
            }
        }

        return collision;
    }

    int TetrisModel::CheckAttaching() {
        int collision = 0;

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                if (figure.current_figure[i][j] == 1) {
                    int x = figure.X + j;
                    int y = figure.Y + i;

                    if (game_info.field[x][y + 1] == 1 || y == 19) {
                        collision = 1;
                    }
                }
            }
        }
        return collision;
    }

    int TetrisModel::CheckLines() {
        this->CleanLine = 0;

        int lines = 0;

        for (int y = 0; y < MAX_Y; y++) {
            int isFull = 1;

            for (int x = 0; x < MAX_X; x++) {
                if (game_info.field[x][y] == 0) {
                    isFull = 0;
                }
            }
            
            if (isFull) {
                lines++;

                for (int y1 = y; y1 > 0; y1--) {

                    for (int x1 = 0; x1 < MAX_X; x1++) {
                        game_info.field[x1][y1] = game_info.field[x1][y1 - 1];
                    }
                }

                for (int x1 = 0; x1 < 10; x1++) {
                    game_info.field[x1][0] = 0;
                }
            }
        }

        if (lines > 0) {
            this->CleanLine = 1;
        }

        return lines;
    }

    void TetrisModel::UpdateField() {

        ClearNext();

        for (int i = 0; i < 4; ++i) {

            for (int j = 0; j < 4; ++j) {
                int x = figure.X + j;
                int y = figure.Y + i;

                if (figure.current_figure[i][j] == 1) {
                    game_info.next[x][y] = figure.current_figure[i][j];
                }
            }
        }
    }

    void TetrisModel::ClearNext() {
        for (int x = 0; x < MAX_X; ++x) {

            for (int y = 0; y < MAX_Y; ++y) {
                game_info.next[x][y] = 0;
            }
        }
    }

    void TetrisModel::SaveFigure() {
        ClearNext();
        for (int i = 0; i < 4; ++i) {

            for (int j = 0; j < 4; ++j) {
                int x = figure.X + j;
                int y = figure.Y + i;
                
                if (figure.current_figure[i][j] == 1) {
                    game_info.field[x][y] = figure.current_figure[i][j];
                }
            }
        }
    }

    void TetrisModel::LinesToScore(int lines) {
        if (lines == 1) {
            game_info.score += 100;
        }

        if (lines == 2) {
            game_info.score += 300;
        }

        if (lines == 3) {
            game_info.score += 700;
        }

        if (lines >= 4) {
            game_info.score += 1500;
        }

        if (game_info.score > game_info.high_score) {
            game_info.high_score = game_info.score;

            std::ofstream highScore(tetrisPath);

            if (highScore.is_open()) {
                highScore << game_info.high_score;
                highScore.close();
            }
        }

        if (game_info.score / 600 > 9) {
            game_info.level = 10;
        } else {
            game_info.level = game_info.score / 600 + 1;
        }
        game_info.speed = game_info.level;
    }

    int TetrisModel::IsShiftTime() {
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

    int TetrisModel::CanSpawn() {
        int collision = 0;

        for (int i = 0; i < 4; ++i) {

            for (int j = 0; j < 4; ++j) {
                if (figure.current_figure[i][j] == 1) {
                    int x = figure.X + j;
                    int y = figure.Y + i;

                    if (y == 0 && game_info.field[x][y] == 1) {
                        collision = 1;
                    }
                }
            }
        }

        return collision;
    }

    TetrisModel *TetrisModel::GetInstance() {
        static TetrisModel instance;
        static bool initialized = false;

        if (!initialized) {
            instance.TetrisInit();
            initialized = true;
        }

        return &instance;
    }

    void TetrisModel::ResetGame() {
        TetrisInit();
        game_state = GameState::START;
        action = UserAction::NoAction;
        figure = {};
    }

    GameInfo TetrisModel::GetGameInfo() { 
        return game_info; 
    }

    GameInfo& TetrisModel::getLinkGameInfo() { 
        return game_info; 
    }

    FigureInfo TetrisModel::GetFigureInfo() {
        return figure;
    }

    FigureInfo& TetrisModel::getLinkFigureInfo() {
        return figure;
    }

    int TetrisModel::testCheckLines() {
        return CheckLines();
    }

    int TetrisModel::testCheckAttaching() {
        return CheckAttaching();
    }

    void TetrisModel::testRotate() {
        Rotate();
    }

    void TetrisModel::testLinesToScore(int lines) {
        LinesToScore(lines);
    }

    void TetrisModel::UserInput(UserAction act) {
        action = act; 
    }

}  // namespace vp
