#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);

    // fill the combo box with the ressource levels (printed text = file name, data = path)
    for (const QString& dossier : {":/levels/levels", ":/levels/Xsokoban"}) {
        for (const QString& fichier : QDir(dossier).entryList(QDir::Files)) {
            ui->levelComboBox->addItem(fichier, dossier + "/" + fichier);
        }
    }

    aiTimer = new QTimer(this);
    connect(aiTimer, &QTimer::timeout, this, &MainWindow::onAiTick);

    menuBackground.load(":/images/images/menuBackground.png");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent* e){
    QWidget::paintEvent(e);
    QPainter painter(this);

    if (ui->stackedWidget->currentWidget() == ui->game) {
        if (currentGame) {
            currentGame->show(&painter, width(), height());
        }
    }
    else {
        painter.drawPixmap(rect(), menuBackground);
    }
}

void MainWindow::keyPressEvent(QKeyEvent * event){   //event loop, cest un peu la boucle du jeu, on detecte les touche utiliser par le joueur afin deffectuer les action quil souhaite realiser
    // the key press are useful only during a game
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

    if (currentGame->checkWin()) showMenu();

    this->repaint();
}

Map MainWindow::loadSelectedLevel() const {
    return Load::loadMap(ui->levelComboBox->currentData().toString().toStdString());
}

void MainWindow::onAiTick() {
    currentGame->stepAi();
    this->repaint();
}

void MainWindow::showMenu(){
    currentGame.reset();
    aiTimer->stop();
    ui->stackedWidget->setCurrentWidget(ui->menu);
    this->repaint();
}

void MainWindow::showGame(){
    switch (gameType) {
    case 0:
        currentGame = std::make_unique<SingleGame>(loadSelectedLevel());
        break;
    case 1:
        currentGame = std::make_unique<AgainstAiGame>(loadSelectedLevel());
        break;
    default :
        break;
    }

    aiTimer->start(500);

    // we cannot go before the first level either after the last
    ui->previousButton->setEnabled(ui->levelComboBox->currentIndex() > 0);
    ui->nextButton->setEnabled(ui->levelComboBox->currentIndex() < ui->levelComboBox->count() - 1);

    ui->stackedWidget->setCurrentWidget(ui->game);
    this->repaint();
}

void MainWindow::on_soloButton_clicked()
{
    gameType = 0;
    ui->stackedWidget->setCurrentWidget(ui->levelPage);
    this->repaint();
}

void MainWindow::on_botButton_clicked()
{
    gameType = 1;
    ui->stackedWidget->setCurrentWidget(ui->levelPage);
    this->repaint();
}

// to do ____

void MainWindow::on_versusButton_clicked()
{
    gameType = 2;
    ui->stackedWidget->setCurrentWidget(ui->versusPage);
    this->repaint();
}

// ____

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
