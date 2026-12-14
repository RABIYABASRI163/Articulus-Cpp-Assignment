
#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <vector>

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;

    void onKeyboard(unsigned char key, int x, int y) override;

    void onMouseButton(int button, int state, int x, int y) override;

    void onMouseMotion(int x, int y) override;

private:
    static const int GRID_SIZE = 20;

    // Application modes
    int currentMode;

    // Grid selection
    std::vector<bool> selectedPoints;

    // Problem 1: Circle Rasterization
    bool isDragging;
    bool hasCircle;

    float centerX;
    float centerY;

    float currentX;
    float currentY;

    float circleRadius;

    float innerRadius;
    float outerRadius;

    // Problem 2: Best-Fit Circle
    bool hasFittedCircle;

    float fittedCenterX;
    float fittedCenterY;
    float fittedRadius;

    // Problem 3: Ellipse Drawing
    bool isEllipseDragging;
    bool hasEllipse;

    float ellipseStartX;
    float ellipseStartY;

    float ellipseCenterX;
    float ellipseCenterY;

    float ellipseRadiusX;
    float ellipseRadiusY;

    // Common functions
    void resetGrid();
    void drawGrid();
    void drawResults();

    // Problem 1
    void calculateCirclePoints();

    // Problem 2
    void selectGridPoint(int x, int y);
    void calculateBestFitCircle();

    // Problem 3
    void drawEllipse(
        GLint cx,
        GLint cy,
        GLfloat radiusX,
        GLfloat radiusY,
        GLubyte red,
        GLubyte green,
        GLubyte blue
    );
};

#endif
