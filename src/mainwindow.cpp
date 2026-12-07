#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDir>
#include "Load.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->menu);

    // remplit le menu deroulant avec les niveaux des ressources (texte affiche = nom du fichier, donnee = chemin)
    for (const QString& dossier : {":/levels/levels", ":/levels/Xsokoban"}) {
        for (const QString& fichier : QDir(dossier).entryList(QDir::Files)) {
            ui->levelComboBox->addItem(fichier, dossier + "/" + fichier);
        }
    }

    menuBackground.load(":/images/images/menuBackground.png");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent* e){   //affiche a l'ecran tt les choses a afficher
    QWidget::paintEvent(e);
    QPainter painter(this);

    if (ui->stackedWidget->currentWidget() == ui->game) {
        if (currentGame) {
            currentGame->show(&painter, width(), height());
        }
    }
    else {
        painter.drawPixmap(rect(), menuBackground); // fond pour le menu, le choix du niveau et le versus
    }
}

void MainWindow::keyPressEvent(QKeyEvent * event){   //event loop, cest un peu la boucle du jeu, on detecte les touche utiliser par le joueur afin deffectuer les action quil souhaite realiser
    //les touches ne servent que pendant une partie
    if (ui->stackedWidget->currentWidget() != ui->game || !currentGame) {
        return;
    }

    switch (event->key()){
    case Qt::Key_Left : currentGame->getMap().movePlayer(Direction::Left);
        break;
    case Qt::Key_Right : currentGame->getMap().movePlayer(Direction::Right);
        break;
    case Qt::Key_Up : currentGame->getMap().movePlayer(Direction::Up);
        break;
    case Qt::Key_Down : currentGame->getMap().movePlayer(Direction::Down);
        break;
    case Qt::Key_Space : currentGame->reset(loadSelectedLevel());
        break;
    default:
        break;
    }

    if (currentGame->getMap().winCheck()) showMenu();

    this->repaint();
}

Map MainWindow::loadSelectedLevel() const {
    return Load::loadMap(ui->levelComboBox->currentData().toString().toStdString());
}

void MainWindow::showMenu(){
    currentGame.reset(); // on quitte la partie en cours
    ui->stackedWidget->setCurrentWidget(ui->menu);
    this->repaint();
}

void MainWindow::showGame(){
    currentGame = std::make_unique<SingleGame>(loadSelectedLevel());

    // on ne peut pas aller avant le premier niveau ni apres le dernier
    ui->previousButton->setEnabled(ui->levelComboBox->currentIndex() > 0);
    ui->nextButton->setEnabled(ui->levelComboBox->currentIndex() < ui->levelComboBox->count() - 1);

    ui->stackedWidget->setCurrentWidget(ui->game);
    this->repaint();
}

void MainWindow::on_soloButton_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->levelPage);
    this->repaint();
}

// A faire
void MainWindow::on_versusButton_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->versusPage);
    this->repaint();
}

// A faire
void MainWindow::on_botButton_clicked()
{
    showGame();
}

void MainWindow::on_playButton_clicked()
{
    showGame();
}

void MainWindow::on_previousButton_clicked()
{
    ui->levelComboBox->setCurrentIndex(ui->levelComboBox->currentIndex() - 1);
    showGame();
}

void MainWindow::on_nextButton_clicked()
{
    ui->levelComboBox->setCurrentIndex(ui->levelComboBox->currentIndex() + 1);
    showGame();
}

void MainWindow::on_exitButton_clicked()
{
    showMenu();
}
