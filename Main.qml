import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import BGDesktopView

Window {
    id: mainWindow
    width: 640
    height: 640
    visible: true

    title: qsTr("VP BrickGame 2.0")
    // flags: Qt.Window | Qt.WindowCloseButtonHint | Qt.CustomizeWindowHint

    FontLoader {
        id: benderFont
        source: "fonts/bender-bold.otf"
    }

    BrickGameDesktopView {
        id: gamePixel // Создаем экземпляр BrickGameDesktopView
    }

    Rectangle {
        anchors.fill: parent
        color: "#8fbc8f"

        Image {
            id: backImage
            source: "images/back.png"
            anchors.fill: parent
            fillMode: Image.PreserveAspectCrop
            smooth: true
        }

        // gradient: Gradient {
        //     GradientStop { position: 0.0; color: "#8fbc8f" } // sea green
        //     GradientStop { position: 1.0; color: "#add8e6" } // light blue
        // }

        // для отслеживания fullscreen
        property bool isFullScreen: false 
        
        // для отслеживания pause
        property bool isPause: false    
          
        property string pause_info: "Press `P` to continue"
     
        // индекс текущей кнопки
        property int currentButtonIndex0: 1
        property int currentButtonIndex3: 1

        // массив кнопок для навигации
        property var buttons0: [control1, control2, control3]
        property var buttons3: [control1_1, control1_2]

        // Функция для обновления фокуса кнопок (JS)
        function updateButtonFocus0() {
            for (var i = 0; i < buttons0.length; i++) {
                // Получаем доступ к фону кнопки
                var buttonBackground = buttons0[i].background;
                if (buttonBackground) {
                    buttonBackground.opacity = (i === currentButtonIndex0) ? 1.0 : 0.7; // Изменяем прозрачность для фокуса
                }
            }
        }

        function updateButtonFocus3() {
            for (var i = 0; i < buttons3.length; i++) {
                // Получаем доступ к фону кнопки
                var buttonBackground = buttons3[i].background;
                if (buttonBackground) {
                    buttonBackground.opacity = (i === currentButtonIndex3) ? 1.0 : 0.7; // Изменяем прозрачность для фокуса
                }
            }
        }

        Keys.onPressed: function(event) {
            if (stackedWidget.currentIndex === 0) {
                if (event.key === Qt.Key_Escape) {       // game over
                    Qt.quit();
                }

                // Обработка навигации в меню
                if (event.key === Qt.Key_Up) {
                    if (currentButtonIndex0 > 0) {
                        currentButtonIndex0--;
                        updateButtonFocus0();
                    }
                    event.accepted = true;
                } else if (event.key === Qt.Key_Down) {
                    if (currentButtonIndex0 < buttons0.length - 1) {
                        currentButtonIndex0++;
                        updateButtonFocus0();
                    }
                    event.accepted = true;
                } else if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                    buttons0[currentButtonIndex0].clicked();
                    press_info1.visible = true;
                    press_info2.visible = true;
                    event.accepted = true;
                }

                if (event.key === Qt.Key_F) {           // fullscreen
                    if (isFullScreen) {
                        mainWindow.showNormal();        // out
                        isFullScreen = false;
                    } else {
                        mainWindow.showFullScreen();    // in
                        isFullScreen = true;
                    }
                    event.accepted = true;
                }

            } else if (stackedWidget.currentIndex === 1 || stackedWidget.currentIndex === 2) { // screen TETRIS and SNAKE
                
                if (event.key === Qt.Key_Escape) {       // game over
                    gamePixel.setUserActionTerminate();
                    event.accepted = true;
                }

                if (event.key === Qt.Key_P) {
                    if (isPause) { // Если игра на паузе
                        gamePixel.setUserActionPause(); // Возобновить игру
                        press_info1.text = pause_info;  // Изменить текст
                        press_info1.visible = false;    
                        press_info2.text = pause_info;  
                        press_info2.visible = false;
                    } else { // Если игра не на паузе
                        gamePixel.setUserActionPause(); // Пауза
                        press_info1.text = pause_info;  // Изменить текст
                        press_info1.visible = true;     // Показать текст
                        press_info2.text = pause_info;  
                        press_info2.visible = true;     
                    }
                    isPause = !isPause; // инверт
                    event.accepted = true;
                }

                if (event.key === Qt.Key_S) {           // start
                    gamePixel.setUserActionStart();
                    press_info1.visible = false;
                    press_info2.visible = false;
                }

                if (event.key === Qt.Key_Left) {        // left
                    gamePixel.setUserActionLeft();
                }

                if (event.key === Qt.Key_Up) {          // up
                    gamePixel.setUserActionUp();
                    event.accepted = true;
                }

                if (event.key === Qt.Key_Down) {        // down
                    gamePixel.setUserActionDown();
                    event.accepted = true;
                }

                if (event.key === Qt.Key_Right) {       // right
                    gamePixel.setUserActionRight();
                    event.accepted = true;
                }

                if (event.key === Qt.Key_F) {           // fullscreen
                    if (isFullScreen) {
                        mainWindow.showNormal();        // out
                        isFullScreen = false;
                    } else {
                        mainWindow.showFullScreen();    // in
                        isFullScreen = true;
                    }
                }

                if (event.key === Qt.Key_I) {           // тест
                    gamePixel.setUserActionTest1();
                }

                if (event.key === Qt.Key_O) {           // тест
                    gamePixel.setUserActionTest2();
                }

            } else if (stackedWidget.currentIndex === 3) {  // screen GAME OVER
                if (event.key === Qt.Key_Escape) {       
                    Qt.quit();
                }

                // Обработка навигации в меню
                if (event.key === Qt.Key_Up) {
                    if (currentButtonIndex3 > 0) {
                        currentButtonIndex3--;
                        updateButtonFocus3();
                    }

                } else if (event.key === Qt.Key_Down) {
                    if (currentButtonIndex3 < buttons3.length - 1) {
                        currentButtonIndex3++;
                        updateButtonFocus3();
                    }
                    event.accepted = true;
                } else if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                    buttons3[currentButtonIndex3].clicked();
                }

                if (event.key === Qt.Key_F) {           // fullscreen
                    if (isFullScreen) {
                        mainWindow.showNormal();        // out
                        isFullScreen = false;
                    } else {
                        mainWindow.showFullScreen();    // in
                        isFullScreen = true;
                    }
                    event.accepted = true;
                }
            }
        }

        // основной StackLayout для переключения между экранами
        StackLayout {
            id: stackedWidget
            anchors.fill: parent

            // Экран меню
            Item {
                id: menu
                width: parent.width
                height: parent.height
                focus: true

                Column {
                    anchors.centerIn: parent
                    spacing: menu.height - (menu.height * 0.95)

                    Button {
                        id: control1
                        text: "TETRIS"
                        // font.family: gridtileFont.name
                        font.pointSize: (menu.width > 0 && menu.height > 0) ? (menu.width / menu.height) * 42 : 42
                        font.weight: 600
                        width: menu.width
                        leftInset: menu.width / 8
                        rightInset: menu.width / 8
                        height: menu.height / 5

                        hoverEnabled: false

                        onClicked: {
                            stackedWidget.currentIndex = 1; // Переход на экран игры Tetris
                            gamePixel.buttonTetrisClick();
                        }

                        background: Rectangle {
                            opacity: 0.7
                            color: control1.down ? "#faab00" : "#FAFA27"
                            border.color: "#000000"
                            border.width: (menu.width / menu.height) * 5.0
                            radius: (control3.width / control3.height) * 6.0

                        }

                    }

                    Button {
                        id: control2
                        hoverEnabled: false
                        text: "SNAKE"
                        // font.family: benderFont.name
                        font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 42 : 42
                        font.weight: 600
                        width: menu.width
                        leftInset: menu.width / 8
                        rightInset: menu.width / 8
                        height: menu.height / 5

                        onClicked: {
                            stackedWidget.currentIndex = 2; // Переход на экран игры Snake
                            gamePixel.buttonSnakeClick();
                        }

                        background: Rectangle {
                            opacity: 0.7
                            color: control2.down ? "#faab00" : "#FAFA27"
                            border.color: "#000000"
                            border.width: (tetris.width / tetris.height) * 5.0
                            radius: (control3.width / control3.height) * 6.0
                        }
                    }

                    Button {
                        id: control3
                        hoverEnabled: false
                        text: "EXIT"
                        // font.family: benderFont.name
                        font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 42 : 42
                        font.weight: 600
                        width: menu.width
                        leftInset: menu.width / 8
                        rightInset: menu.width / 8
                        height: menu.height / 5

                        onClicked: {
                            Qt.quit(); // Закрыть приложение
                        }

                        background: Rectangle {
                            opacity: 0.7
                            color: control3.down ? "#faab00" : "#FAFA27"
                            border.color: "#000000"
                            border.width: (tetris.width / tetris.height) * 5.0
                            radius: (control3.width / control3.height) * 6.0
                        }
                    }

                }

                Column {
                    anchors.centerIn: parent
                    
                    Control {
                        topPadding: menu.height - (menu.height * 0.1)

                        contentItem: Text {
                            text: "VP BrickGame 2.0"
                            font.pointSize: 10
                            color: "white"
                            horizontalAlignment: Text.AlignHCenter
                            anchors.horizontalCenter: parent.horizontalCenter
                        }

                    }

                }
            }

            // Экран игры Tetris (1)
            Item {
                id: tetris
                width: parent.width
                height: parent.height
                focus: true

                Row {
                    anchors.centerIn: parent
                    spacing: 20 // Расстояние между двумя столбцами


                    // Левый столбец с grid_tetris
                    Column {
                        id: grid_tetris
                        width: mainWindow.height / 2
                        spacing: 2
                        
                        // Создание 20 строк
                        Repeater {
                            model: 20 // Количество строк
                            delegate: Row {
                                spacing: 2
                                id: rowDelegate
                                property int rowIndex: index // Индекс строки
                                // Создание 10 ячеек в каждой строке
                                Repeater {
                                    model: 10 // Количество ячеек в строке
                                    delegate: Rectangle {
                                        width: ((tetris.height - (tetris.height * 0.05)) / 20) - 1  // Учитываем отступы
                                        height: width // Делаем ячейку квадратной
                                        // Начальная прозрачность
                                        property real initialOpacity: Math.random() * (0.35 - 0.05) + 0.05 // Случайное значение от 0.05 до 0.35
                                        property real opacityValue: initialOpacity // Устанавливаем начальную прозрачность
                                        color: Qt.rgba(0.0, 1.0, 1.0, opacityValue) // Цвет с изменяющейся прозрачностью
                                        border.color: "#40ffffff" // 25%
                                        border.width: 2

                                        // Вставляем изображение как фон
                                        Image {
                                            id: cellImage
                                            source: (index + (rowDelegate.rowIndex * 10) < gamePixel.imagePaths.length && gamePixel.imagePaths[index + (rowDelegate.rowIndex * 10)] !== undefined) ? gamePixel.imagePaths[index + (rowDelegate.rowIndex * 10)] : ""
                                            anchors.fill: parent
                                            fillMode: Image.PreserveAspectFit
                                            smooth: true
                                            visible: source !== "" // Показываем изображение только если путь не пустой
                                        }

                                        // Анимация изменения прозрачности
                                        SequentialAnimation on opacityValue {
                                            loops: Animation.Infinite // Бесконечный цикл
                                            running: true // Запускаем анимацию
                                            NumberAnimation { 
                                                to: Math.random() * (0.35 - 0.05) + 0.05 // Случайное значение от 0.05 до 0.35
                                                duration: 3000 // Длительность анимации
                                                easing.type: Easing.InOutQuad // Тип easing
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }

                    // Правый столбец с остальными элементами
                    Column {
                        width: (mainWindow.height / 2) - 40
                        spacing: tetris.height - (tetris.height * 0.95) // Расстояние между элементами в правом столбце

                        // Надпись TETRIS по центру
                        Text {
                            text: "TETRIS"
                            font.family: benderFont.name
                            font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 28 : 28
                            color: "white"
                            anchors.horizontalCenter: parent.horizontalCenter
                        }

                        // Таблица для SCORE и HIGH-SCORE
                        Row {
                            spacing: tetris.width - (tetris.width * 0.9) // Расстояние между столбцами таблицы
                            anchors.horizontalCenter: parent.horizontalCenter

                            Column {
                                spacing: 5 // Расстояние между SCORE и его значением
                                Text {
                                    text: "SCORE"
                                    font.family: benderFont.name
                                    font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 14 : 14
                                    color: "white"
                                }
                                Text {
                                    id: score_value_tetris
                                    text: gamePixel.score
                                    font.family: benderFont.name
                                    font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 13 : 13
                                    color: "white"
                                }
                            }

                            Column {
                                spacing: 5 // Расстояние между HI-SCORE и его значением
                                Text {
                                    text: "HI-SCORE"
                                    font.family: benderFont.name
                                    font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 14 : 14
                                    color: "white"
                                }
                                Text {
                                    id: highscore_value_tetris
                                    text: gamePixel.high_score
                                    font.family: benderFont.name
                                    font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 13 : 13
                                    color: "white"
                                }
                            }
                        }

                        // Надпись NEXT и grid_next
                        Column {
                            spacing: 30 // Расстояние между NEXT и grid_next
                            anchors.horizontalCenter: parent.horizontalCenter

                            Text {
                                anchors.horizontalCenter: parent.horizontalCenter
                                text: "NEXT"
                                font.family: benderFont.name
                                font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 14 : 14
                                color: "white"
                            }

                            // grid_NEXT 4x4
                            Column {
                                id: grid_next
                                anchors.horizontalCenter: parent.horizontalCenter
                                spacing: 2
                                Repeater {
                                    model: 4 // Количество строк
                                    delegate: Row {
                                        spacing: 2
                                        id: rowDelegate2
                                        property int rowIndex: index // Индекс строки
                                        Repeater {
                                            model: 4 // Количество ячеек в строке
                                            delegate: Rectangle {
                                                width: (tetris.width / tetris.height) * 29   // Ширина ячейки
                                                height: (tetris.width / tetris.height) * 29   // Высота ячейки
                                                color: "#00000000"
                                                border.color: "#00000000"
                                                border.width: 2

                                                // Вставляем изображение как фон
                                                Image {
                                                    id: cellImage2
                                                    anchors.fill: parent
                                                    source: (index + (rowDelegate2.rowIndex * 4) < gamePixel.imagePaths2.length && gamePixel.imagePaths2[index + (rowDelegate2.rowIndex * 4)] !== undefined) ? gamePixel.imagePaths2[index + (rowDelegate2.rowIndex * 4)] : "" // Получаем путь к изображению
                                                    fillMode: Image.PreserveAspectFit // Сохраняем пропорции изображения и обрезаем, если необходимо
                                                    smooth: true // Увеличивает качество изображения
                                                    visible: source !== "" // Показываем изображение только если путь не пустой
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        // Таблица для SPEED и LEVEL
                        Row {
                            spacing: tetris.width - (tetris.width * 0.9) // Расстояние между столбцами таблицы
                            anchors.horizontalCenter: parent.horizontalCenter

                            Column {
                                spacing: 5 // Расстояние между SPEED и его значением
                                Text {
                                    text: "SPEED"
                                    font.family: benderFont.name
                                    font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 14 : 14
                                    color: "white"
                                }
                                Text {
                                    id: speed_value_tetris
                                    text: gamePixel.speed
                                    font.family: benderFont.name
                                    font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 13 : 13
                                    color: "white"
                                }
                            }

                            Column {
                                spacing: 5 // Расстояние между LEVEL и его значением
                                Text {
                                    text: "LEVEL"
                                    font.family: benderFont.name
                                    font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 14 : 14
                                    color: "white"
                                }
                                Text {
                                    id: speed_level_tetris
                                    text: gamePixel.level
                                    font.family: benderFont.name
                                    font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 13 : 13
                                    color: "white"
                                }
                            }
                        }

                        // Дополнительная информация
                        TextEdit {
                            id: text_help1
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "ESC - Quit\nP - Pause\nF - Full Screen\nArrowUp - Rotate\nArrowLeft - Left\nArrowRight - Right\nArrowDown - Down"
                            font.family: benderFont.name
                            font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 12 : 12
                            color: "white"
                            readOnly: true // Запретить редактирование
                        }

                        Text {
                            id: press_info1
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "Press `S` to start"
                            font.family: benderFont.name
                            font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 18 : 18
                            color: "white"
                            // Анимация мигания
                            opacity: 1.0 // Начальная непрозрачность
                            // Анимация мигания
                            SequentialAnimation on opacity {
                                loops: Animation.Infinite // Бесконечный цикл
                                running: true // Запускаем анимацию
                                NumberAnimation {
                                    duration: 500 // Длительность анимации
                                    from: 1.0
                                    to: 0.0
                                }
                                NumberAnimation {
                                    duration: 500 // Длительность анимации
                                    from: 0.0
                                    to: 1.0
                                }
                            }
                        }
                    }
                }
            }

            // Экран игры Snake (2)
            Item {
                id: snake
                width: parent.width
                height: parent.height
                focus: true

                Row {
                    anchors.centerIn: parent
                    spacing: 20 // Расстояние между двумя столбцами


                    // Левый столбец с grid_tetris
                    Column {
                        id: grid_snake
                        width: mainWindow.height / 2
                        spacing: 2
                        
                        // Создание 20 строк
                        Repeater {
                            model: 20 // Количество строк
                            delegate: Row {
                                spacing: 2
                                id: rowDelegate
                                property int rowIndex: index // Индекс строки
                                // Создание 10 ячеек в каждой строке
                                Repeater {
                                    model: 10 // Количество ячеек в строке
                                    delegate: Rectangle {
                                        width: ((snake.height - (snake.height * 0.05)) / 20) - 1  // Учитываем отступы
                                        height: width // Делаем ячейку квадратной
                                        // Начальная прозрачность
                                        property real initialOpacity: Math.random() * (0.35 - 0.05) + 0.05 // Случайное значение от 0.05 до 0.35
                                        property real opacityValue: initialOpacity // Устанавливаем начальную прозрачность
                                        color: Qt.rgba(0.0, 1.0, 1.0, opacityValue) // Цвет с изменяющейся прозрачностью
                                        border.color: "#40ffffff" // 25%
                                        border.width: 2

                                        // Вставляем изображение как фон
                                        Image {
                                            id: cellImage
                                            source: (index + (rowDelegate.rowIndex * 10) < gamePixel.imagePaths.length && gamePixel.imagePaths[index + (rowDelegate.rowIndex * 10)] !== undefined) ? gamePixel.imagePaths[index + (rowDelegate.rowIndex * 10)] : ""
                                            anchors.fill: parent
                                            fillMode: Image.PreserveAspectFit
                                            smooth: true
                                            visible: source !== "" // Показываем изображение только если путь не пустой
                                        }

                                        // Анимация изменения прозрачности
                                        SequentialAnimation on opacityValue {
                                            loops: Animation.Infinite // Бесконечный цикл
                                            running: true // Запускаем анимацию
                                            NumberAnimation { 
                                                to: Math.random() * (0.35 - 0.05) + 0.05 // Случайное значение от 0.05 до 0.35
                                                duration: 3000 // Длительность анимации
                                                easing.type: Easing.InOutQuad // Тип easing
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }

                    // Правый столбец с остальными элементами
                    Column {
                        width: (mainWindow.height / 2) - 40
                        spacing: snake.height - (snake.height * 0.95) // Расстояние между элементами в правом столбце

                        // Надпись snake по центру
                        Text {
                            text: "SNAKE"
                            font.family: benderFont.name
                            font.pointSize: (snake.width > 0 && snake.height > 0) ? (snake.width / snake.height) * 28 : 28
                            color: "white"
                            anchors.horizontalCenter: parent.horizontalCenter
                        }

                        // Таблица для SCORE и HIGH-SCORE
                        Row {
                            spacing: snake.width - (snake.width * 0.9) // Расстояние между столбцами таблицы
                            anchors.horizontalCenter: parent.horizontalCenter

                            Column {
                                spacing: 5 // Расстояние между SCORE и его значением
                                Text {
                                    text: "SCORE"
                                    font.family: benderFont.name
                                    font.pointSize: (snake.width > 0 && snake.height > 0) ? (snake.width / snake.height) * 14 : 14
                                    color: "white"
                                }
                                Text {
                                    id: score_value_snake
                                    text: gamePixel.score
                                    font.family: benderFont.name
                                    font.pointSize: (snake.width > 0 && snake.height > 0) ? (snake.width / snake.height) * 13 : 13
                                    color: "white"
                                }
                            }

                            Column {
                                spacing: 5 // Расстояние между HI-SCORE и его значением
                                Text {
                                    text: "HI-SCORE"
                                    font.family: benderFont.name
                                    font.pointSize: (snake.width > 0 && snake.height > 0) ? (snake.width / snake.height) * 14 : 14
                                    color: "white"
                                }
                                Text {
                                    id: highscore_value_snake
                                    text: gamePixel.high_score
                                    font.family: benderFont.name
                                    font.pointSize: (snake.width > 0 && snake.height > 0) ? (snake.width / snake.height) * 13 : 13
                                    color: "white"
                                }
                            }
                        }

                        // Таблица для SPEED и LEVEL
                        Row {
                            spacing: snake.width - (snake.width * 0.9) // Расстояние между столбцами таблицы
                            anchors.horizontalCenter: parent.horizontalCenter

                            Column {
                                spacing: 5 // Расстояние между SPEED и его значением
                                Text {
                                    text: "SPEED"
                                    font.family: benderFont.name
                                    font.pointSize: (snake.width > 0 && snake.height > 0) ? (snake.width / snake.height) * 14 : 14
                                    color: "white"
                                }
                                Text {
                                    id: speed_value_snake
                                    text: gamePixel.speed
                                    font.family: benderFont.name
                                    font.pointSize: (snake.width > 0 && snake.height > 0) ? (snake.width / snake.height) * 13 : 13
                                    color: "white"
                                }
                            }

                            Column {
                                spacing: 5 // Расстояние между LEVEL и его значением
                                Text {
                                    text: "LEVEL"
                                    font.family: benderFont.name
                                    font.pointSize: (snake.width > 0 && snake.height > 0) ? (snake.width / snake.height) * 14 : 14
                                    color: "white"
                                }
                                Text {
                                    id: speed_level_snake
                                    text: gamePixel.level
                                    font.family: benderFont.name
                                    font.pointSize: (snake.width > 0 && snake.height > 0) ? (snake.width / snake.height) * 13 : 13
                                    color: "white"
                                }
                            }
                        }

                        // Дополнительная информация
                        TextEdit {
                            id: text_help2
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "ESC - Quit\nP - Pause\nF - Full Screen\nArrowUp - Rotate\nArrowLeft - Left\nArrowRight - Right\nArrowDown - Down"
                            font.family: benderFont.name
                            font.pointSize: (snake.width > 0 && snake.height > 0) ? (snake.width / snake.height) * 12 : 12
                            color: "white"
                            readOnly: true // Запретить редактирование
                        }

                        Text {
                            id: press_info2
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "Press `S` to start"
                            font.family: benderFont.name
                            font.pointSize: (snake.width > 0 && snake.height > 0) ? (snake.width / snake.height) * 18 : 18
                            color: "white"
                            // Анимация мигания
                            opacity: 1.0 // Начальная непрозрачность
                            // Анимация мигания
                            SequentialAnimation on opacity {
                                loops: Animation.Infinite // Бесконечный цикл
                                running: true // Запускаем анимацию
                                NumberAnimation {
                                    duration: 500 // Длительность анимации
                                    from: 1.0
                                    to: 0.0
                                }
                                NumberAnimation {
                                    duration: 500 // Длительность анимации
                                    from: 0.0
                                    to: 1.0
                                }
                            }
                        }
                    }
                }
            }

            // Экран Game Over (3)
            Item {
                id: game_over
                width: parent.width
                height: parent.height
                focus: true

                Column {
                    anchors.centerIn: parent
                    // anchors.top: parent.top
                    // anchors.topMargin: 25
                    spacing: game_over.height - (game_over.height * 0.965) // Добавляем отступы между элементами

                    Text {
                        text: "GAME OVER"
                        font.family: benderFont.name
                        font.pointSize: (game_over.width > 0 && game_over.height > 0) ? (game_over.width / game_over.height) * 48 : 48
                        font.weight: 700
                        anchors.horizontalCenter: parent.horizontalCenter
                        color: "red"
                    }

                    // Используем Row для размещения двух столбиков
                    Row {
                        anchors.horizontalCenter: parent.horizontalCenter
                        spacing: game_over.width / 4 // Отступ между столбиками

                        Column {
                            spacing: 10 // Отступ между строками

                            Text {
                                text: "LEVEL"
                                font.family: benderFont.name
                                font.pointSize: (game_over.width > 0 && game_over.height > 0) ? (game_over.width / game_over.height) * 24 : 24
                                color: "white"
                            }
                            Text {
                                text: "SCORE"
                                font.family: benderFont.name
                                font.pointSize: (game_over.width > 0 && game_over.height > 0) ? (game_over.width / game_over.height) * 24 : 24
                                color: "white"
                            }
                            Text {
                                text: "HIGH-SCORE"
                                font.family: benderFont.name
                                font.pointSize: (game_over.width > 0 && game_over.height > 0) ? (game_over.width / game_over.height) * 24 : 24
                                font.weight: 700
                                color: "white"
                            }
                        }

                        Column {
                            spacing: 10 // Отступ между строками

                            Text {
                                text: gamePixel.level // Здесь можно заменить на значение уровня
                                font.family: benderFont.name
                                font.pointSize: (game_over.width > 0 && game_over.height > 0) ? (game_over.width / game_over.height) * 24 : 24
                                color: "white"
                            }
                            Text {
                                text: gamePixel.score // Значение счета
                                font.family: benderFont.name
                                font.pointSize: (game_over.width > 0 && game_over.height > 0) ? (game_over.width / game_over.height) * 24 : 24
                                color: "white"
                            }
                            Text {
                                text: gamePixel.high_score // Здесь можно заменить на значение high-score
                                font.family: benderFont.name
                                font.pointSize: (game_over.width > 0 && game_over.height > 0) ? (game_over.width / game_over.height) * 24 : 24
                                font.weight: 700
                                color: "white"
                            }
                        }
                    }

                    // Кнопки
                    Column {
                        spacing: game_over.height - (game_over.height * 0.95) // Отступ между кнопками

                        Button {
                            id: control1_1
                            hoverEnabled: false
                            text: "MAIN MENU"
                            // font.family: benderFont.name
                            font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 42 : 42
                            font.weight: 600
                            width: game_over.width
                            leftInset: game_over.width / 8
                            rightInset: game_over.width / 8
                            height: game_over.height / 5

                            onClicked: {
                                stackedWidget.currentIndex = 0; // Вернуться в меню
                            }

                            background: Rectangle {
                                opacity: 0.7
                                color: control1_1.down ? "#faab00" : "#FAFA27"
                                border.color: "#000000"
                                border.width: (tetris.width / tetris.height) * 5.0
                                radius: (control1_1.width / control1_1.height) * 6.0
                            }
                        }

                        Button {
                            id: control1_2
                            hoverEnabled: false
                            text: "EXIT"
                            // font.family: benderFont.name
                            font.pointSize: (tetris.width > 0 && tetris.height > 0) ? (tetris.width / tetris.height) * 42 : 42
                            font.weight: 600
                            width: game_over.width
                            leftInset: game_over.width / 8
                            rightInset: game_over.width / 8
                            height: game_over.height / 5

                            onClicked: {
                                Qt.quit(); // Закрыть приложение
                            }

                            background: Rectangle {
                                opacity: 0.7
                                color: control1_2.down ? "#faab00" : "#FAFA27"
                                border.color: "#000000"
                                border.width: (tetris.width / tetris.height) * 5.0
                                radius: (control1_2.width / control1_2.height) * 6.0
                            }
                        }
                    }
                }

                // VP BrickGame 2.0
                Column {
                    anchors.centerIn: parent
                    
                    Control {
                        topPadding: game_over.height - (game_over.height * 0.1)

                        contentItem: Text {
                            text: "VP BrickGame 2.0"
                            font.pointSize: 10
                            color: "white"
                            horizontalAlignment: Text.AlignHCenter
                            anchors.horizontalCenter: parent.horizontalCenter
                        }

                    }

                }
            }
        }
      
        // подключение поступившего сигнала
        Connections {
            target: gamePixel
            function onChangeScreen(ind){
                stackedWidget.currentIndex = ind
            }
        }
    }
}
