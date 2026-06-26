#ifdef CLI

#include "gui/cli/brick_game_cli_view.h"

int main() {
    vp::BrickGameCliView view;

    view.start_ncurses();
    view.MenuLoop();
    view.end_ncurses();

    return 0;
}

#endif

#ifdef GUI

#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include "gui/desktop/brick_game_desktop_view.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    qmlRegisterType<vp::BrickGameDesktopView>("BGDesktopView", 1, 0, "BrickGameDesktopView");

    QQmlApplicationEngine engine;

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    
    engine.loadFromModule("brick_game_desktop_view", "Main");

    return app.exec();
}

#endif