#include "display.h"

#include <QDebug>

Display::Display() {

}

void Display::DisplayMap(QPainter* p, int width, int height, const Map& map) const {
    drawSingleMap(p, QRect(0, 0, width, height), map);
}

void Display::DisplayMap(QPainter* p, int width, int height, const Map& playerMap, const Map& aiMap) const {
    int gap = 10; // petit espace visuel entre les deux maps
    int leftWidth = (width - gap) / 2;
    int rightWidth = width - gap - leftWidth;

    drawSingleMap(p, QRect(0, 0, leftWidth, height), playerMap);
    drawSingleMap(p, QRect(leftWidth + gap, 0, rightWidth, height), aiMap);
}

void Display::drawSingleMap(QPainter* p, const QRect& area, const Map& map) const {
    int w = map.getWidth();
    int h = map.getHeight();
    if (w <= 0 || h <= 0) return;

    int cell_w = area.width() / w;
    int cell_h = area.height() / h;

    QColor gridColor1(20, 30, 45);
    QColor gridColor2(30, 45, 65);

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            int x = area.x() + j * cell_w;
            int y = area.y() + i * cell_h;

            switch (map.getDisplayCells({i, j})) {
            case 0: {
                QColor currentColor = ((i + j) & 1) ? gridColor2 : gridColor1;
                p->fillRect(x, y, cell_w, cell_h, currentColor);
                break;
            }
            case 1:
                p->drawPixmap(x, y, cell_w, cell_h, wallTexture);
                break;
            case 2:
                p->drawPixmap(x, y, cell_w, cell_h, depotTexture);
                break;
            case 3:
                p->drawPixmap(x, y, cell_w, cell_h, boxTexture);
                break;
            case 4:
                p->drawPixmap(x, y, cell_w, cell_h, playerTexture);
                break;
            case 5:
                p->drawPixmap(x, y, cell_w, cell_h, boxDoneTexture);
                break;
            default:
                break;
            }
        }
    }
}

/*
void Display::drawSingleMap(QPainter* p, const QRect& area, const Map& map) const {
    int w = map.getWidth();
    int h = map.getHeight();
    if (w <= 0 || h <= 0) return;

    int cell_w = area.width() / w;
    int cell_h = area.height() / h;

    QColor gridColor1(20, 30, 45);
    QColor gridColor2(30, 45, 65);

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            QBrush currentBruch;
            switch (map.getDisplayCells({i, j})) {
            case 0: {
                QColor currentColor = ((i + j) & 1) ? gridColor2 : gridColor1;
                currentBruch.setStyle(Qt::SolidPattern);
                currentBruch.setColor(currentColor);
                break;
            }
            case 1:
                currentBruch.setTexture(wallTexture.scaled(cell_w, cell_h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
                break;
            case 2:
                currentBruch.setTexture(depotTexture.scaled(cell_w, cell_h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
                break;
            case 3:
                currentBruch.setTexture(boxTexture.scaled(cell_w, cell_h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
                break;
            case 4:
                currentBruch.setTexture(playerTexture.scaled(cell_w, cell_h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
                break;
            case 5:
                currentBruch.setTexture(boxDoneTexture.scaled(cell_w, cell_h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
                break;
            default:
                break;
            }

            int x = area.x() + j * cell_w;
            int y = area.y() + i * cell_h;
            p->fillRect(x, y, cell_w, cell_h, currentBruch);
        }
    }
}
*/
