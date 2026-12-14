
#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <vector>

struct GridPoint
{
    double x;
    double y;
    bool selected;
};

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

    std::vector<GridPoint> gridPoints;

    unsigned int previousWidth;
    unsigned int previousHeight;

    double gridSpacing;
    int currentMode;

    // Circle parameters.
    double centerX;
    double centerY;
    double radius;
    double innerRadius;
    double outerRadius;

    bool isDragging;
    bool hasCircle;
    bool hasBounds;

    // Ellipse parameters.
    double ellipseX = 0.0;
    double ellipseY = 0.0;
    double majorAxis = 0.0;
    double minorAxis = 0.0;
    double ellipseAngle = 0.0;

    bool hasEllipse = false;

    // Grid functions.
    void initializeGrid();
    void drawGrid();
    void resetGrid();

    // Circle rasterization functions.
    void rasterizeCircle();
    void resetCircle();
    void drawCircleResult();

    // Point selection and circle fitting.
    void selectPoint(int x, int y);
    void fitCircle();

    // Ellipse fitting functions.
    void fitEllipse();
    void drawEllipseResult();

    // Mathematical functions.
    bool solveLinearSystem(
        double matrix[3][4],
        double result[3]
    );

    double calculateDistance(
        double x1, double y1,
        double x2, double y2
    );
};

#endif
