#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QKeyEvent>
#include <QDir>
#include <QTimer>

#include "game.h"
#include "singlegame.h"
#include "againstaigame.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow{
    Q_OBJECT

    public:
        MainWindow(QWidget *parent = nullptr);
        ~MainWindow();

        void paintEvent(QPaintEvent* e);
        void keyPressEvent(QKeyEvent * event);

        void showMenu();
        void showGame();

    private slots:
        // main menu
        void on_soloButton_clicked();
        void on_versusButton_clicked();
        void on_botButton_clicked();

        // level page
        void on_playButton_clicked();

        // game page
        void on_previousButton_clicked();
        void on_nextButton_clicked();
        void on_exitButton_clicked();

        // AI timer
        void onAiTick();

    private:
        Ui::MainWindow *ui;
        std::unique_ptr<Game> currentGame;
        int gameType = 0;
        QTimer* aiTimer = nullptr;

        QPixmap menuBackground;

        Map loadSelectedLevel() const;

};
#endif // MAINWINDOW_H
