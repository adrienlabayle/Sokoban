#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QKeyEvent>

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
        // menu principal
        void on_soloButton_clicked();
        void on_versusButton_clicked();
        void on_botButton_clicked();

        // page de choix du niveau
        void on_playButton_clicked();

        // page de jeu
        void on_previousButton_clicked();
        void on_nextButton_clicked();
        void on_exitButton_clicked();

    private:
        Ui::MainWindow *ui;
        std::unique_ptr<Game> currentGame; // nullptr tant qu'aucune partie n'est lancee

        QPixmap menuBackground;

        Map loadSelectedLevel() const;

};
#endif // MAINWINDOW_H
