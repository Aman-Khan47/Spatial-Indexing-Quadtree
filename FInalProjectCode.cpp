#include <graphics.h>
using namespace std;

/* ---------------- Point ---------------- */
struct Point {
    int x, y;
};

/* ---------------- QuadNode ---------------- */
struct QuadNode {
    int xMin, yMin, xMax, yMax;
    bool divided, hasPoint;
    Point point;

    QuadNode *NE, *NW, *SE, *SW;

    QuadNode(int xmin, int ymin, int xmax, int ymax) {
        xMin = xmin; yMin = ymin;
        xMax = xmax; yMax = ymax;
        divided = false;
        hasPoint = false;
        NE = NW = SE = SW = NULL;
    }

    bool contains(Point p) {
        return (p.x >= xMin && p.x <= xMax &&
                p.y >= yMin && p.y <= yMax);
    }

    void subdivide() {
        int mx = (xMin + xMax) / 2;
        int my = (yMin + yMax) / 2;
        NE = new QuadNode(mx, yMin, xMax, my);
        NW = new QuadNode(xMin, yMin, mx, my);
        SE = new QuadNode(mx, my, xMax, yMax);
        SW = new QuadNode(xMin, my, mx, yMax);
        divided = true;
    }

    void insert(Point p) {
        if (!contains(p)) return;

        if (!hasPoint && !divided) {
            point = p;
            hasPoint = true;
            return;
        }

        if (!divided) {
            subdivide();
            insert(point);
            hasPoint = false;
        }

        NE->insert(p);
        NW->insert(p);
        SE->insert(p);
        SW->insert(p);
    }

    int countPoints() {
        int count = hasPoint ? 1 : 0;
        if (divided) {
            count += NE->countPoints();
            count += NW->countPoints();
            count += SE->countPoints();
            count += SW->countPoints();
        }
        return count;
    }

    void draw() {
        setcolor(LIGHTGRAY);
        rectangle(xMin, yMin, xMax, yMax);

        if (hasPoint) {
            setcolor(WHITE);
            circle(point.x, point.y, 3);
        }

        if (divided) {
            NE->draw();
            NW->draw();
            SE->draw();
            SW->draw();
        }
    }
};

/* ---------------- UI ---------------- */
void drawUI(int count) {
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(160, 10, (char*)"SPATIAL QUADTREE DEMO");

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(650, 120, (char*)"CONTROLS");

    // Count Button
    rectangle(640, 160, 780, 200);
    outtextxy(675, 175, (char*)"COUNT");

    // Clear Button
    rectangle(640, 220, 780, 260);
    outtextxy(685, 235, (char*)"CLEAR");

    // Count Display
    char text[30];
    sprintf(text, "Count: %d", count);
    outtextxy(650, 300, text);

    outtextxy(10, 460, (char*)"Left Click: Insert Point | ESC: Exit");
}

/* ---------------- Main ---------------- */
int main() {
    initwindow(820, 500, "Spatial Quadtree GUI");


    QuadNode* root = new QuadNode(0, 50, 620, 440);
    int totalCount = 0;

    while (true) {
        if (ismouseclick(WM_LBUTTONDOWN)) {
            int x, y;
            getmouseclick(WM_LBUTTONDOWN, x, y);

            // Insert points
            if (x < 620 && y > 50 && y < 440) {
                root->insert({x, y});
            }

            // COUNT button
            if (x >= 640 && x <= 780 && y >= 160 && y <= 200) {
                totalCount = root->countPoints();
            }

            // CLEAR button
            if (x >= 640 && x <= 780 && y >= 220 && y <= 260) {
                delete root;
                root = new QuadNode(0, 50, 620, 440);
                totalCount = 0;
            }
        }

        if (kbhit() && getch() == 27) break;

        cleardevice();
        drawUI(totalCount);
        root->draw();
        delay(30);
    }

    closegraph();
    return 0;
}
