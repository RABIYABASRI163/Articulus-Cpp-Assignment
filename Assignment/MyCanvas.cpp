
#include "MyCanvas.h"

#include <iostream>
#include <cmath>
#include <algorithm>
#include <cstdlib>

namespace
{
    // Solve a 3 x 3 linear system using Gaussian elimination
    bool solve3x3(double matrix[3][4], double result[3])
    {
        for (int i = 0; i < 3; i++)
        {
            int pivotRow = i;

            for (int j = i + 1; j < 3; j++)
            {
                if (std::fabs(matrix[j][i]) >
                    std::fabs(matrix[pivotRow][i]))
                {
                    pivotRow = j;
                }
            }

            double largest = 0.0;

            for (int j = i; j < 3; j++)
            {
                largest = std::max(
                    largest,
                    std::fabs(matrix[j][i])
                );
            }

            if (largest < 1.0e-12)
                return false;

            for (int j = i; j < 4; j++)
            {
                std::swap(
                    matrix[i][j],
                    matrix[pivotRow][j]
                );
            }

            for (int j = i + 1; j < 3; j++)
            {
                double factor =
                    matrix[j][i] / matrix[i][i];

                for (int k = i; k < 4; k++)
                {
                    matrix[j][k] -=
                        factor * matrix[i][k];
                }
            }
        }

        for (int i = 2; i >= 0; i--)
        {
            double value = matrix[i][3];

            for (int j = i + 1; j < 3; j++)
            {
                value -= matrix[i][j] * result[j];
            }

            result[i] = value / matrix[i][i];

            if (!std::isfinite(result[i]))
                return false;
        }

        return true;
    }
}


// Constructor

MyCanvas::MyCanvas()
    : currentMode(1),
    selectedPoints(GRID_SIZE* GRID_SIZE, false),

    isDragging(false),
    hasCircle(false),

    centerX(0.0f),
    centerY(0.0f),

    currentX(0.0f),
    currentY(0.0f),

    circleRadius(0.0f),

    innerRadius(0.0f),
    outerRadius(0.0f),

    hasFittedCircle(false),

    fittedCenterX(0.0f),
    fittedCenterY(0.0f),
    fittedRadius(0.0f),

    isEllipseDragging(false),
    hasEllipse(false),

    ellipseStartX(0.0f),
    ellipseStartY(0.0f),

    ellipseCenterX(0.0f),
    ellipseCenterY(0.0f),

    ellipseRadiusX(0.0f),
    ellipseRadiusY(0.0f)
{
    std::cout << "\nC++ Coding Challenge\n";
    std::cout << "Press 1: Circle Rasterization\n";
    std::cout << "Press 2: Best-Fit Circle\n";
    std::cout << "Press 3: Ellipse Drawing\n";
    std::cout << "Press C: Clear Grid\n";
    std::cout << "Press ESC: Exit\n";
}

MyCanvas::~MyCanvas()
{
}


// Reset everything

void MyCanvas::resetGrid()
{
    std::fill(
        selectedPoints.begin(),
        selectedPoints.end(),
        false
    );

    isDragging = false;
    hasCircle = false;
    hasFittedCircle = false;

    circleRadius = 0.0f;
    innerRadius = 0.0f;
    outerRadius = 0.0f;

    fittedRadius = 0.0f;

    isEllipseDragging = false;
    hasEllipse = false;

    ellipseStartX = 0.0f;
    ellipseStartY = 0.0f;

    ellipseCenterX = 0.0f;
    ellipseCenterY = 0.0f;

    ellipseRadiusX = 0.0f;
    ellipseRadiusY = 0.0f;

    refresh();
}


// Draw the grid

void MyCanvas::drawGrid()
{
    float spacingX = (float)_width / GRID_SIZE;
    float spacingY = (float)_height / GRID_SIZE;

    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int col = 0; col < GRID_SIZE; col++)
        {
            float x = (col + 0.5f) * spacingX;
            float y = (row + 0.5f) * spacingY;

            int index = row * GRID_SIZE + col;

            if (selectedPoints[index])
            {
                drawPoint((GLint)x, (GLint)y, 0, 0, 255);
            }
            else
            {
                drawPoint((GLint)x, (GLint)y, 127, 127, 127);
            }
        }
    }
}


// PROBLEM 1: Circle Rasterization

void MyCanvas::calculateCirclePoints()
{
    float spacingX = (float)_width / GRID_SIZE;
    float spacingY = (float)_height / GRID_SIZE;

    float tolerance = 0.5f *
        std::sqrt(spacingX * spacingX + spacingY * spacingY);

    float minimumDistance = 1.0e30f;
    float maximumDistance = 0.0f;
    float closestError = 1.0e30f;

    int closestIndex = -1;
    int selectedCount = 0;

    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int col = 0; col < GRID_SIZE; col++)
        {
            float x = (col + 0.5f) * spacingX;
            float y = (row + 0.5f) * spacingY;

            float dx = x - centerX;
            float dy = y - centerY;

            float distance = std::sqrt(dx * dx + dy * dy);

            float error = std::fabs(distance - circleRadius);

            int index = row * GRID_SIZE + col;

            if (error < closestError)
            {
                closestError = error;
                closestIndex = index;
            }

            if (error <= tolerance)
            {
                selectedPoints[index] = true;

                minimumDistance = std::min(minimumDistance, distance);
                maximumDistance = std::max(maximumDistance, distance);

                selectedCount++;
            }
        }
    }

    if (selectedCount == 0 && closestIndex >= 0)
    {
        selectedPoints[closestIndex] = true;

        int row = closestIndex / GRID_SIZE;
        int col = closestIndex % GRID_SIZE;

        float x = (col + 0.5f) * spacingX;
        float y = (row + 0.5f) * spacingY;

        float dx = x - centerX;
        float dy = y - centerY;

        float distance = std::sqrt(dx * dx + dy * dy);

        minimumDistance = distance;
        maximumDistance = distance;

        selectedCount = 1;
    }

    innerRadius = minimumDistance;
    outerRadius = maximumDistance;

    std::cout << "Problem 1 completed.\n";
    std::cout << "Selected points: " << selectedCount << std::endl;
}


// PROBLEM 2: Select grid points

void MyCanvas::selectGridPoint(int x, int y)
{
    float spacingX = (float)_width / GRID_SIZE;
    float spacingY = (float)_height / GRID_SIZE;

    float threshold = 0.5f *
        std::sqrt(spacingX * spacingX + spacingY * spacingY);

    float minimumDistance = 1.0e30f;
    int nearestIndex = -1;

    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int col = 0; col < GRID_SIZE; col++)
        {
            float pointX = (col + 0.5f) * spacingX;
            float pointY = (row + 0.5f) * spacingY;

            float dx = pointX - x;
            float dy = pointY - y;

            float distance = std::sqrt(dx * dx + dy * dy);

            if (distance < minimumDistance)
            {
                minimumDistance = distance;
                nearestIndex = row * GRID_SIZE + col;
            }
        }
    }

    if (nearestIndex >= 0 && minimumDistance <= threshold)
    {
        selectedPoints[nearestIndex] =
            !selectedPoints[nearestIndex];

        hasFittedCircle = false;

        int count = 0;

        for (size_t i = 0; i < selectedPoints.size(); i++)
        {
            if (selectedPoints[i])
                count++;
        }

        std::cout << "Selected points: " << count << std::endl;
    }
    else
    {
        std::cout << "Click closer to a grid point.\n";
    }

    refresh();
}


// PROBLEM 2: Best-fit circle

void MyCanvas::calculateBestFitCircle()
{
    std::vector<double> xValues;
    std::vector<double> yValues;

    float spacingX = (float)_width / GRID_SIZE;
    float spacingY = (float)_height / GRID_SIZE;

    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int col = 0; col < GRID_SIZE; col++)
        {
            int index = row * GRID_SIZE + col;

            if (selectedPoints[index])
            {
                xValues.push_back((col + 0.5) * spacingX);
                yValues.push_back((row + 0.5) * spacingY);
            }
        }
    }

    int n = (int)xValues.size();

    std::cout << "\nBest-Fit Circle Calculation\n";
    std::cout << "Selected points: " << n << std::endl;

    if (n < 3)
    {
        std::cout << "Error: At least 3 points are required.\n";
        hasFittedCircle = false;
        refresh();
        return;
    }

    double meanX = 0.0;
    double meanY = 0.0;

    for (int i = 0; i < n; i++)
    {
        meanX += xValues[i];
        meanY += yValues[i];
    }

    meanX /= n;
    meanY /= n;

    double sumU2 = 0.0;
    double sumV2 = 0.0;
    double sumUV = 0.0;

    double sumU = 0.0;
    double sumV = 0.0;

    double sumUW = 0.0;
    double sumVW = 0.0;
    double sumW = 0.0;

    for (int i = 0; i < n; i++)
    {
        double u = xValues[i] - meanX;
        double v = yValues[i] - meanY;

        double w = u * u + v * v;

        sumU2 += u * u;
        sumV2 += v * v;
        sumUV += u * v;

        sumU += u;
        sumV += v;

        sumUW += u * w;
        sumVW += v * w;
        sumW += w;
    }

    double matrix[3][4] =
    {
        { sumU2, sumUV, sumU, -sumUW },
        { sumUV, sumV2, sumV, -sumVW },
        { sumU, sumV, (double)n, -sumW }
    };

    double result[3] = { 0.0, 0.0, 0.0 };

    if (!solve3x3(matrix, result))
    {
        std::cout << "Error: Points are collinear or unstable.\n";
        hasFittedCircle = false;
        refresh();
        return;
    }

    double A = result[0];
    double B = result[1];
    double C = result[2];

    double fittedX = meanX - A / 2.0;
    double fittedY = meanY - B / 2.0;

    double radiusSquared =
        (A * A + B * B) / 4.0 - C;

    if (!std::isfinite(fittedX) ||
        !std::isfinite(fittedY) ||
        !std::isfinite(radiusSquared) ||
        radiusSquared <= 0.0)
    {
        std::cout << "Error: Invalid circle parameters.\n";
        hasFittedCircle = false;
        refresh();
        return;
    }

    double radius = std::sqrt(radiusSquared);

    if (!std::isfinite(radius) || radius <= 0.0)
    {
        std::cout << "Error: Invalid radius.\n";
        hasFittedCircle = false;
        refresh();
        return;
    }

    fittedCenterX = (float)fittedX;
    fittedCenterY = (float)fittedY;
    fittedRadius = (float)radius;

    hasFittedCircle = true;

    std::cout << "\nBest-fit circle generated!\n";
    std::cout << "Center X: " << fittedCenterX << std::endl;
    std::cout << "Center Y: " << fittedCenterY << std::endl;
    std::cout << "Radius: " << fittedRadius << std::endl;

    refresh();
}


// PROBLEM 3: Draw ellipse

void MyCanvas::drawEllipse(
    GLint cx,
    GLint cy,
    GLfloat radiusX,
    GLfloat radiusY,
    GLubyte red,
    GLubyte green,
    GLubyte blue)
{
    const int numSlices = 100;

    // Convert mouse Y coordinate to OpenGL coordinates
    GLfloat glY = (GLfloat)_height - cy;

    glColor3ub(red, green, blue);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < numSlices; i++)
    {
        GLfloat angle =
            2.0f * 3.14159265f * i / numSlices;

        GLfloat x = cx + radiusX * std::cos(angle);
        GLfloat y = glY + radiusY * std::sin(angle);

        glVertex2f(x, y);
    }

    glEnd();
}


// Draw all results

void MyCanvas::drawResults()
{
    // Problem 1
    if (isDragging || hasCircle)
    {
        glLineWidth(3.0f);

        drawCircle(
            (GLint)centerX,
            (GLint)centerY,
            (GLuint)(circleRadius + 0.5f),
            0, 0, 255
        );

        if (hasCircle)
        {
            glLineWidth(1.3f);

            drawCircle(
                (GLint)centerX,
                (GLint)centerY,
                (GLuint)(innerRadius + 0.5f),
                255, 0, 0
            );

            drawCircle(
                (GLint)centerX,
                (GLint)centerY,
                (GLuint)(outerRadius + 0.5f),
                255, 0, 0
            );
        }
    }

    // Problem 2
    if (hasFittedCircle)
    {
        glLineWidth(2.5f);

        drawCircle(
            (GLint)fittedCenterX,
            (GLint)fittedCenterY,
            (GLuint)(fittedRadius + 0.5f),
            0, 180, 0
        );
    }

    // Problem 3
    if (isEllipseDragging || hasEllipse)
    {
        glLineWidth(2.5f);

        drawEllipse(
            (GLint)ellipseCenterX,
            (GLint)ellipseCenterY,
            ellipseRadiusX,
            ellipseRadiusY,
            180, 0, 180
        );
    }

    glLineWidth(1.3f);
}


// Display

void MyCanvas::display()
{
    clear();
    drawGrid();
    drawResults();
    swapBuffers();
}


// Mouse handling

void MyCanvas::onMouseButton(
    int button,
    int state,
    int x,
    int y)
{
    if (button != GLUT_LEFT_BUTTON)
        return;

    // Problem 1
    if (currentMode == 1)
    {
        if (state == GLUT_DOWN)
        {
            resetGrid();

            centerX = (float)x;
            centerY = (float)y;

            currentX = (float)x;
            currentY = (float)y;

            circleRadius = 0.0f;

            isDragging = true;
            hasCircle = false;
        }
        else if (state == GLUT_UP && isDragging)
        {
            currentX = (float)x;
            currentY = (float)y;

            float dx = currentX - centerX;
            float dy = currentY - centerY;

            circleRadius = std::sqrt(dx * dx + dy * dy);

            isDragging = false;
            hasCircle = true;

            calculateCirclePoints();
        }
    }

    // Problem 2
    else if (currentMode == 2)
    {
        if (state == GLUT_DOWN)
        {
            selectGridPoint(x, y);
        }
    }

    // Problem 3
    else if (currentMode == 3)
    {
        if (state == GLUT_DOWN)
        {
            ellipseStartX = (float)x;
            ellipseStartY = (float)y;

            ellipseCenterX = ellipseStartX;
            ellipseCenterY = ellipseStartY;

            ellipseRadiusX = 0.0f;
            ellipseRadiusY = 0.0f;

            isEllipseDragging = true;
            hasEllipse = false;
        }
        else if (state == GLUT_UP && isEllipseDragging)
        {
            ellipseCenterX =
                (ellipseStartX + x) / 2.0f;

            ellipseCenterY =
                (ellipseStartY + y) / 2.0f;

            ellipseRadiusX =
                std::fabs(x - ellipseStartX) / 2.0f;

            ellipseRadiusY =
                std::fabs(y - ellipseStartY) / 2.0f;

            isEllipseDragging = false;
            hasEllipse = true;
        }
    }

    refresh();
}


// Mouse movement

void MyCanvas::onMouseMotion(int x, int y)
{
    // Problem 1
    if (currentMode == 1 && isDragging)
    {
        currentX = (float)x;
        currentY = (float)y;

        float dx = currentX - centerX;
        float dy = currentY - centerY;

        circleRadius = std::sqrt(dx * dx + dy * dy);

        refresh();
    }

    // Problem 3
    if (currentMode == 3 && isEllipseDragging)
    {
        ellipseCenterX =
            (ellipseStartX + x) / 2.0f;

        ellipseCenterY =
            (ellipseStartY + y) / 2.0f;

        ellipseRadiusX =
            std::fabs(x - ellipseStartX) / 2.0f;

        ellipseRadiusY =
            std::fabs(y - ellipseStartY) / 2.0f;

        refresh();
    }
}


// Keyboard handling

void MyCanvas::onKeyboard(
    unsigned char key,
    int,
    int)
{
    switch (key)
    {
    case 27:
        std::exit(0);
        break;

    case '1':
        currentMode = 1;
        resetGrid();

        std::cout << "\nProblem 1: Circle Rasterization\n";
        std::cout << "Drag the mouse to draw a circle.\n";
        break;

    case '2':
        currentMode = 2;
        resetGrid();

        std::cout << "\nProblem 2: Best-Fit Circle\n";
        std::cout << "Click grid points to select or deselect.\n";
        std::cout << "Press G to generate the best-fit circle.\n";
        break;

    case '3':
        currentMode = 3;
        resetGrid();

        std::cout << "\nProblem 3: Ellipse Drawing\n";
        std::cout << "Drag the mouse to draw an ellipse.\n";
        break;

    case 'g':
    case 'G':
        if (currentMode == 2)
        {
            calculateBestFitCircle();
        }
        else
        {
            std::cout << "Press 2 first to enter Problem 2.\n";
        }
        break;

    case 'c':
    case 'C':
        resetGrid();
        std::cout << "Grid cleared.\n";
        break;

    default:
        break;
    }

    refresh();
}
