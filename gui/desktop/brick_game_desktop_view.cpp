#include "brick_game_desktop_view.h"

namespace vp {
    BrickGameDesktopView::BrickGameDesktopView(QObject *parent) : QObject(parent) {

        srand(static_cast<unsigned int>(time(nullptr)));

        current_game = GameType::None;
        action = UserAction::NoAction;
        tetris_controller = nullptr;
        snake_controller = nullptr;
        SFX = nullptr;

        connect(this, &BrickGameDesktopView::gameInfoChanged, this, &BrickGameDesktopView::onGameInfoChanged);
        
        timer = new QTimer(this);
        timer->setTimerType(Qt::PreciseTimer);

        connect(timer, &QTimer::timeout, this, &BrickGameDesktopView::UpdateGame);
    }

    QString BrickGameDesktopView::getScore() const { 
        return QString("%1").arg(game_info.score, 5, 10, QChar('0')); 
    }

    QString BrickGameDesktopView::getHighScore() const { 
        return QString("%1").arg(game_info.high_score, 5, 10, QChar('0')); 
    }

    QString BrickGameDesktopView::getSpeed() const { 
        return QString("%1").arg(game_info.speed, 2, 10, QChar('0'));
    }

    QString BrickGameDesktopView::getLevel() const { 
        return QString("%1").arg(game_info.level, 2, 10, QChar('0'));
    }

    void BrickGameDesktopView::UpdateGame() {

        if (current_game == GameType::Tetris) {
            figure_info = tetris_controller->GetFigureInfo();
            game_info = tetris_controller->UpdateCurrentState();
            game_state = tetris_controller->GetGameState();
            tetris_controller->UserInput(action, false);
            action = UserAction::NoAction;
            emit gameInfoChanged(); // сигнал

            if (game_state == GameState::GAME_OVER) {
                timer->stop();
                game_state = tetris_controller->GetGameState();
            }
            
        } else if (current_game == GameType::Snake) {
            game_info = snake_controller->UpdateCurrentState();
            game_state = snake_controller->GetGameState();
            snake_controller->UserInput(action, false);
            action = UserAction::NoAction;

            emit gameInfoChanged(); // сигнал

            if (game_state == GameState::GAME_OVER) {
                timer->stop();
                game_state = snake_controller->GetGameState();
            }
        }

    }
    
    //= slots
    void BrickGameDesktopView::setUserActionStart() {
        action = UserAction::Start;
        PaintEvent();

        if (game_state == GameState::START) {
            PlaySound(snd_fight);    
        }
    }

    

    void BrickGameDesktopView::setUserActionUp() {
        action = UserAction::Up;

        if (current_game == GameType::Tetris) {
            PlaySound(snd_rotate);
        }
    }

    void BrickGameDesktopView::setUserActionDown() {
        action = UserAction::Down;
        PaintEvent();
    }

    void BrickGameDesktopView::setUserActionLeft() {
        action = UserAction::Left;
        PaintEvent();
    }

    void BrickGameDesktopView::setUserActionRight() {
        action = UserAction::Right;
        PaintEvent();
    }

    void BrickGameDesktopView::setUserActionPause() {
        
        action = UserAction::Pause;

        PaintEvent();

        // qDebug() << "push [P] UserAction::Pause ->>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> " << static_cast<int>(action);
    }

    void BrickGameDesktopView::setUserActionTerminate() {
        PrintGameOverBanner();
    }

    void BrickGameDesktopView::setUserActionTest1() {
        GameInfo& test1 = tetris_controller->getLinkScores();
        test1.score += 1500;
    }

    void BrickGameDesktopView::setUserActionTest2() {
        GameInfo& test2 = tetris_controller->getLinkScores();
        test2.score = 0;
    }

    void BrickGameDesktopView::buttonTetrisClick() {
        current_game = GameType::Tetris;
        tetris_controller = new TetrisController();
        game_info = tetris_controller->UpdateCurrentState();
        game_state = tetris_controller->GetGameState();
        game_state = GameState::START;
        action = UserAction::NoAction;

        timer->start(20);
    }

    void BrickGameDesktopView::buttonSnakeClick() {
        current_game = GameType::Snake;
        snake_controller = new SnakeController();
        game_info = snake_controller->UpdateCurrentState();
        game_state = snake_controller->GetGameState();
        game_state = GameState::START;
        action = UserAction::NoAction;

        timer->start(20);
    }

    void BrickGameDesktopView::onGameInfoChanged() {
        PaintEvent();

        if (game_state == GameState::ATTACHING) {
            PlaySound(snd_drop);
        }

        if (current_game == GameType::Tetris) {
            CleanLineSound();
        }
    }
    //=/ slots
    
    void BrickGameDesktopView::PaintEvent() {
        if (current_game == GameType::Snake) { // если змейка

            if (game_state != GameState::GAME_OVER) {

                if (game_state == GameState::START) {
                    PrintField();
                } else {
                    PrintField();
                }
            } else {
                PrintGameOverBanner();
            }
        } else if (current_game == GameType::Tetris) { // если тетрис
            
            if (game_state != GameState::GAME_OVER) {

                if (game_state == GameState::START) {
                    PrintField();
                } else {
                    PrintNextFigure();
                    PrintField();
                }
            } else {
                PrintGameOverBanner();
            }
        }
    }
    
    void BrickGameDesktopView::PrintField() {
        imagePaths.clear(); // очистка

        for (int y = 0; y < MAX_Y; ++y) {
            for (int x = 0; x < MAX_X; ++x) {
                if (game_info.field[x][y] == 1) {

                    imagePaths.append(gem_green);
                
                } else if (game_info.next[x][y] == 1) {
                    
                    imagePaths.append(gem_blue);
                
                } else {
                    
                    imagePaths.append(""); // пустая ячейка

                }
            }
        }
        
        emit imagePathsChanged(); // сигнал для QML
    }

    void BrickGameDesktopView::PrintNextFigure() {

        imagePaths2.clear(); // очистка

        for (int y = 0; y < 4; ++y) {
            for (int x = 0; x < 4; ++x) {

                if (figure_info.next_figure[y][x]) { 
                    
                    imagePaths2.append(gem_blue); 
                
                } else {
                    
                    imagePaths2.append(""); // пустая ячейка
                
                }
            }
        }

        emit imagePathsChanged2(); // сигнал для QML
    }

    void BrickGameDesktopView::PrintGameOverBanner() {

        action = UserAction::Terminate;
        
        emit changeScreen(3); // сигнал в QML для переключения экрана
    }

    void BrickGameDesktopView::PlaySound(QString snd) {

        if (SFX) delete SFX;

        SFX = new QSoundEffect(this);

        SFX->setSource(QUrl::fromLocalFile(snd));

        SFX->play();
    }

    void BrickGameDesktopView::CleanLineSound() {

        // текущее время
        auto currentTime = std::chrono::steady_clock::now();
        
        if (soundPlaying == false) {
            if (tetris_controller->getCleanLine() == 1) { // если очистка линии

                PlaySound(snd_shift);

                soundPlaying = true; // устанвока флага

                lastSoundTime = std::chrono::steady_clock::now(); // последнее воспроизведение
            }
        }

        // разница во времени с последнего воспроизведения
        auto duration = std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastSoundTime);

        if (soundPlaying && duration.count() > 4) {

            soundPlaying = false; // сброс флага

        }
    }

}