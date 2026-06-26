#ifndef BRICK_GAME_DESKTOP_VIEW_H
#define BRICK_GAME_DESKTOP_VIEW_H

#include <QVariantList>
#include <QUrl>
#include <QList>
#include <QVector>
#include <QTimer>
#include <QSoundEffect>

// #include <QDebug>

#include "../../controller/snake_controller.h"
#include "../../controller/tetris_controller.h"

namespace vp {

    class BrickGameDesktopView : public QObject {

        Q_OBJECT

    public:
        // объявление конструктора
        BrickGameDesktopView(QObject *parent = nullptr);           
    
        ~BrickGameDesktopView() {
            delete tetris_controller;
            delete snake_controller;
            delete SFX;
        };

        // проперти дял передачи в QML        
        Q_PROPERTY(QList<QString> imagePaths READ getImagePaths NOTIFY imagePathsChanged)
        Q_PROPERTY(QList<QString> imagePaths2 READ getImagePaths2 NOTIFY imagePathsChanged2)

        QList<QString> getImagePaths() const { return imagePaths; }
        QList<QString> getImagePaths2() const { return imagePaths2; }

        Q_PROPERTY(QString score READ getScore NOTIFY gameInfoChanged)
        Q_PROPERTY(QString high_score READ getHighScore NOTIFY gameInfoChanged)
        Q_PROPERTY(QString speed READ getSpeed NOTIFY gameInfoChanged)
        Q_PROPERTY(QString level READ getLevel NOTIFY gameInfoChanged)

        QString getScore() const;
        QString getHighScore() const;
        QString getSpeed() const;
        QString getLevel() const;
    
    signals:
        void gameInfoChanged();
        void imagePathsChanged();
        void imagePathsChanged2();
        void changeScreen(int ind);
    
    public slots:
        // обращенеи из QML
        void setUserActionStart();
        void setUserActionUp();
        void setUserActionDown();
        void setUserActionLeft();
        void setUserActionRight();
        void setUserActionPause();  
        void setUserActionTerminate();
        
        void setUserActionTest1();
        void setUserActionTest2();
        
        void buttonTetrisClick();
        void buttonSnakeClick();

        void onGameInfoChanged();

        void PrintGameOverBanner();

    private:
        TetrisController *tetris_controller;
        SnakeController *snake_controller;
        GameInfo game_info;
        GameState game_state;
        FigureInfo figure_info;
        GameType current_game;
        UserAction action;
        QTimer *timer;

        std::chrono::steady_clock::time_point lastSoundTime; // время последнего срабатывания очистки линии
        bool soundPlaying = false; // воспроизводится ли звук

        QSoundEffect *SFX;

        void PaintEvent();              // обработка вывода на экран
        void PlaySound(QString snd);    // воспроизведение звука
        void CleanLineSound();          // звук очистки линии

        inline void UpdateGame();       // обработка вывода на экран состояний игры
        inline void PrintField();       // вывод поля
        inline void PrintNextFigure();  // вывод следующей фигуры

        // gui
        QList<QString> imagePaths;
        QList<QString> imagePaths2;

        QString gem_green = "images/gem_green.png";
        QString gem_blue = "images/gem_blue.png";
        
        // sounds
        QString snd_fight = "sound/fight.wav";
        QString snd_rotate = "sound/rotation.wav";
        QString snd_drop = "sound/harddroppetite.wav";
        QString snd_shift = "sound/buzzsaw2.wav";
    };

} // namespace vp

#endif // BRICK_GAME_DESKTOP_VIEW_H
