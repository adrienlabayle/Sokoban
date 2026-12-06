#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow), game(Load::loadMap(":/levels/Xsokoban/xsokoban_01.txt"))
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);

    menuBackground.load(":/images/images/menuBackground.png");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent* e){   //affiche a l'ecran tt les choses a afficher
    QWidget::paintEvent(e);
    QPainter painter(this);

    if(ui->stackedWidget->currentIndex()==0){
        painter.drawPixmap(rect(), menuBackground);
    }
    else if(ui->stackedWidget->currentIndex()==1){
        game.show(&painter, width(),height());
        if (game.tryGetSolverResult() != std::nullopt) {
            std::cout << "solution trouee" << std::endl;
        }
        else {
            std::cout << "pas de solution trouvee" << std::endl;
        }
    }
}

void MainWindow::keyPressEvent(QKeyEvent * event){   //event loop, cest un peu la boucle du jeu, on detecte les touche utiliser par le joueur afin deffectuer les action quil souhaite realiser
    switch (event->key()){
    case Qt::Key_Left : game.getMap().movePlayer(Direction::Left);
        break;
    case Qt::Key_Right : game.getMap().movePlayer(Direction::Right);
        break;
    case Qt::Key_Up : game.getMap().movePlayer(Direction::Up);
        break;
    case Qt::Key_Down : game.getMap().movePlayer(Direction::Down);
        break;
    case Qt::Key_Space : game.reset(Load::loadMap(":/levels/Xsokoban/xsokoban_01.txt"));
        break;
    default:
        break;
    }

    if (game.getMap().winCheck()) showMenu();

    this->repaint();
}

void MainWindow::showMenu(){
    ui->stackedWidget->setCurrentIndex(0);
    this->repaint();
}

void MainWindow::showGame(){
    game.reset(Load::loadMap(":/levels/Xsokoban/xsokoban_01.txt"));
    ui->stackedWidget->setCurrentIndex(1);
    this->repaint();
}

void MainWindow::on_menuPlayButton_clicked()
{
    showGame();
}
