
#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <limits>

MyCanvas::MyCanvas()
    : previousWidth(0),
    previousHeight(0),
    gridSpacing(0.0),
    currentMode(1),
    centerX(0.0),
    centerY(0.0),
    radius(0.0),
    innerRadius(0.0),
    outerRadius(0.0),
    isDragging(false),
    hasCircle(false),
    hasBounds(false)
{
    std::cout << "====================================\n";
    std::cout << "Articulus Surgical Coding Challenge\n";
    std::cout << "====================================\n";
    std::cout << "1 - Circle Rasterization\n";
    std::cout << "2 - Best-Fit Circle\n";
    std::cout << "3 - Best-Fit Ellipse\n";
    std::cout << "G - Generate fitted shape\n";
    std::cout << "C - Clear Canvas\n";
    std::cout << "ESC - Exit\n";
    std::cout << "\nProblem 1 active.\n";
}

MyCanvas::~MyCanvas()
{}

// ==========================================
// EUCLIDEAN DISTANCE
// ==========================================

double MyCanvas::calculateDistance(
    double x1, double y1,
    double x2, double y2)
{
    double dx = x2 - x1;
    double dy = y2 - y1;

    return std::sqrt(dx * dx + dy * dy);
}

// ==========================================
// GRID GENERATION
// ==========================================

void MyCanvas::initializeGrid()
{
    gridPoints.clear();

    double canvasSize = static_cast<double>(
        (std::min)(_width, _height)
        );

    double margin = canvasSize * 0.08;

    gridSpacing =
        (canvasSize - 2.0 * margin)
        / (GRID_SIZE - 1);

    double startX =
        (_width - canvasSize) / 2.0 + margin;

    double startY =
        (_height - canvasSize) / 2.0 + margin;

    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int col = 0; col < GRID_SIZE; col++)
        {
            GridPoint point;

            point.x = std::round(
                startX + col * gridSpacing
            );

            point.y = std::round(
                startY + row * gridSpacing
            );

            point.selected = false;

            gridPoints.push_back(point);
        }
    }

    previousWidth = _width;
    previousHeight = _height;
}

// Draw gray and selected blue points.
void MyCanvas::drawGrid()
{
    for (const GridPoint& point : gridPoints)
    {
        int x = static_cast<int>(point.x);
        int y = static_cast<int>(point.y);

        if (point.selected)
        {
            glPointSize(9.0f);
            drawPoint(x, y, 0, 0, 255);
        }
        else
        {
            glPointSize(6.0f);
            drawPoint(x, y, 127, 127, 127);
        }
    }
}

// Clear selected points.
void MyCanvas::resetGrid()
{
    for (GridPoint& point : gridPoints)
    {
        point.selected = false;
    }
}

// Reset all application state.
void MyCanvas::resetCircle()
{
    resetGrid();

    centerX = 0.0;
    centerY = 0.0;
    radius = 0.0;
    innerRadius = 0.0;
    outerRadius = 0.0;

    ellipseX = 0.0;
    ellipseY = 0.0;
    majorAxis = 0.0;
    minorAxis = 0.0;
    ellipseAngle = 0.0;

    isDragging = false;
    hasCircle = false;
    hasBounds = false;
    hasEllipse = false;
}

// ==========================================
// PROBLEM 1: CIRCLE RASTERIZATION
// ==========================================

void MyCanvas::rasterizeCircle()
{
    resetGrid();

    hasBounds = false;

    if (radius <= 0.0 || gridSpacing <= 0.0)
    {
        return;
    }

    double tolerance = gridSpacing * 0.5;

    double minimumDistance =
        (std::numeric_limits<double>::max)();

    double maximumDistance = 0.0;

    int selectedCount = 0;

    for (GridPoint& point : gridPoints)
    {
        double distance = calculateDistance(
            centerX,
            centerY,
            point.x,
            point.y
        );

        double error = std::abs(
            distance - radius
        );

        if (error <= tolerance)
        {
            point.selected = true;

            minimumDistance = (std::min)(
                minimumDistance, distance
                );

            maximumDistance = (std::max)(
                maximumDistance, distance
                );

            selectedCount++;
        }
    }

    if (selectedCount > 0)
    {
        innerRadius = minimumDistance;
        outerRadius = maximumDistance;

        hasBounds = true;
    }

    std::cout << "\nCircle Rasterization Result\n";

    std::cout << "Center: ("
        << centerX << ", "
        << centerY << ")\n";

    std::cout << "Radius: "
        << radius << "\n";

    std::cout << "Selected points: "
        << selectedCount << "\n";

    if (hasBounds)
    {
        std::cout << "Inner radius: "
            << innerRadius << "\n";

        std::cout << "Outer radius: "
            << outerRadius << "\n";
    }
}

// ==========================================
// POINT SELECTION FOR PROBLEMS 2 AND 3
// ==========================================

void MyCanvas::selectPoint(int x, int y)
{
    if (gridSpacing <= 0.0)
    {
        return;
    }

    int nearestIndex = -1;

    double nearestDistance =
        (std::numeric_limits<double>::max)();

    double threshold = (std::min)(
        12.0, gridSpacing * 0.4
        );

    for (size_t i = 0; i < gridPoints.size(); i++)
    {
        double distance = calculateDistance(
            x,
            y,
            gridPoints[i].x,
            gridPoints[i].y
        );

        if (distance < nearestDistance)
        {
            nearestDistance = distance;
            nearestIndex = static_cast<int>(i);
        }
    }

    if (nearestIndex >= 0 &&
        nearestDistance <= threshold)
    {
        GridPoint& point = gridPoints[nearestIndex];

        // Toggle point selection.
        point.selected = !point.selected;

        // Remove previously fitted shapes.
        hasCircle = false;
        hasBounds = false;
        hasEllipse = false;

        int count = 0;

        for (const GridPoint& p : gridPoints)
        {
            if (p.selected)
            {
                count++;
            }
        }

        std::cout << "Point "
            << (point.selected ?
                "selected" : "deselected")
            << ": (" << point.x
            << ", " << point.y << ")\n";

        std::cout << "Total selected points: "
            << count << "\n";
    }
}

// ==========================================
// GAUSSIAN ELIMINATION
// ==========================================

bool MyCanvas::solveLinearSystem(
    double matrix[3][4],
    double result[3])
{
    const double EPSILON = 1e-10;

    for (int col = 0; col < 3; col++)
    {
        int pivot = col;

        for (int row = col + 1; row < 3; row++)
        {
            if (std::abs(matrix[row][col]) >
                std::abs(matrix[pivot][col]))
            {
                pivot = row;
            }
        }

        if (std::abs(matrix[pivot][col]) < EPSILON)
        {
            return false;
        }

        if (pivot != col)
        {
            for (int j = 0; j < 4; j++)
            {
                std::swap(
                    matrix[col][j],
                    matrix[pivot][j]
                );
            }
        }

        double divisor = matrix[col][col];

        for (int j = col; j < 4; j++)
        {
            matrix[col][j] /= divisor;
        }

        for (int row = 0; row < 3; row++)
        {
            if (row == col)
            {
                continue;
            }

            double factor = matrix[row][col];

            for (int j = col; j < 4; j++)
            {
                matrix[row][j] -=
                    factor * matrix[col][j];
            }
        }
    }

    for (int i = 0; i < 3; i++)
    {
        result[i] = matrix[i][3];

        if (!std::isfinite(result[i]))
        {
            return false;
        }
    }

    return true;
}

// ==========================================
// PROBLEM 2: BEST-FIT CIRCLE
// ==========================================

void MyCanvas::fitCircle()
{
    std::vector<GridPoint> selectedPoints;

    for (const GridPoint& point : gridPoints)
    {
        if (point.selected)
        {
            selectedPoints.push_back(point);
        }
    }

    hasCircle = false;
    hasBounds = false;
    hasEllipse = false;

    if (selectedPoints.size() < 3)
    {
        std::cout
            << "Error: Select at least 3 points.\n";

        return;
    }

    double n = static_cast<double>(
        selectedPoints.size()
        );

    double meanX = 0.0;
    double meanY = 0.0;

    for (const GridPoint& point : selectedPoints)
    {
        meanX += point.x;
        meanY += point.y;
    }

    meanX /= n;
    meanY /= n;

    // Normalize coordinates.
    double scale = 0.0;

    for (const GridPoint& point : selectedPoints)
    {
        double distance = calculateDistance(
            meanX,
            meanY,
            point.x,
            point.y
        );

        scale = (std::max)(scale, distance);
    }

    if (scale <= 1e-10)
    {
        std::cout << "Error: Invalid points.\n";
        return;
    }

    double matrix[3][4] = {};

    // Circle equation:
    // u^2 + v^2 + A*u + B*v + C = 0

    for (const GridPoint& point : selectedPoints)
    {
        double u = (point.x - meanX) / scale;
        double v = (point.y - meanY) / scale;

        double row[3] = { u, v, 1.0 };

        double target = -(u * u + v * v);

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                matrix[i][j] += row[i] * row[j];
            }

            matrix[i][3] += row[i] * target;
        }
    }

    double result[3] = {};

    if (!solveLinearSystem(matrix, result))
    {
        std::cout
            << "Error: Points are collinear "
            << "or numerically unstable.\n";

        return;
    }

    double A = result[0];
    double B = result[1];
    double C = result[2];

    double fittedX = -A / 2.0;
    double fittedY = -B / 2.0;

    double radiusSquared =
        fittedX * fittedX +
        fittedY * fittedY - C;

    if (!std::isfinite(radiusSquared) ||
        radiusSquared <= 0.0)
    {
        std::cout << "Error: Invalid circle.\n";
        return;
    }

    double newCenterX = meanX + fittedX * scale;
    double newCenterY = meanY + fittedY * scale;
    double newRadius = std::sqrt(radiusSquared) * scale;

    double minCoordinate =
        (std::numeric_limits<GLint>::lowest)();

    double maxCoordinate =
        (std::numeric_limits<GLint>::max)();

    double maxRadius =
        (std::numeric_limits<GLuint>::max)();

    if (!std::isfinite(newCenterX) ||
        !std::isfinite(newCenterY) ||
        !std::isfinite(newRadius) ||
        newCenterX < minCoordinate ||
        newCenterX > maxCoordinate ||
        newCenterY < minCoordinate ||
        newCenterY > maxCoordinate ||
        newRadius < 0.5 ||
        newRadius > maxRadius)
    {
        std::cout
            << "Error: Circle cannot be rendered.\n";

        return;
    }

    centerX = newCenterX;
    centerY = newCenterY;
    radius = newRadius;

    hasCircle = true;

    // Calculate RMS fitting error.
    double squaredError = 0.0;

    for (const GridPoint& point : selectedPoints)
    {
        double distance = calculateDistance(
            centerX,
            centerY,
            point.x,
            point.y
        );

        double error = distance - radius;

        squaredError += error * error;
    }

    double rmsError = std::sqrt(squaredError / n);

    std::cout << "\nBest-Fit Circle Result\n";

    std::cout << "Selected points: "
        << selectedPoints.size() << "\n";

    std::cout << "Center: ("
        << centerX << ", "
        << centerY << ")\n";

    std::cout << "Radius: "
        << radius << "\n";

    std::cout << "RMS error: "
        << rmsError << " pixels\n";

    std::cout
        << "Circle generated successfully.\n";
}

// ==========================================
// BONUS PROBLEM: BEST-FIT ELLIPSE
// ==========================================

void MyCanvas::fitEllipse()
{
    hasEllipse = false;
    hasCircle = false;
    hasBounds = false;

    std::vector<GridPoint> selectedPoints;

    double meanX = 0.0;
    double meanY = 0.0;

    // Collect selected points.
    for (const GridPoint& point : gridPoints)
    {
        if (point.selected)
        {
            selectedPoints.push_back(point);

            meanX += point.x;
            meanY += point.y;
        }
    }

    // An ellipse requires at least five
    // suitably positioned points.
    if (selectedPoints.size() < 5)
    {
        std::cout
            << "Error: Select at least 5 points.\n";

        return;
    }

    double n = static_cast<double>(
        selectedPoints.size()
        );

    meanX /= n;
    meanY /= n;

    // Normalize coordinates.
    double scale = 0.0;

    for (const GridPoint& point : selectedPoints)
    {
        double distance = calculateDistance(
            meanX,
            meanY,
            point.x,
            point.y
        );

        scale = (std::max)(scale, distance);
    }

    if (scale <= 1e-10)
    {
        std::cout << "Error: Invalid points.\n";
        return;
    }

    // Ellipse equation:
    // A*u^2 + B*u*v + C*v^2 + D*u + E*v = 1

    double matrix[5][6] = {};

    for (const GridPoint& point : selectedPoints)
    {
        double u = (point.x - meanX) / scale;
        double v = (point.y - meanY) / scale;

        double row[5] =
        {
            u * u,
            u * v,
            v * v,
            u,
            v
        };

        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                matrix[i][j] += row[i] * row[j];
            }

            matrix[i][5] += row[i];
        }
    }

    // Solve the five-variable linear system
    // using Gaussian elimination.

    const double EPSILON = 1e-10;

    for (int col = 0; col < 5; col++)
    {
        int pivot = col;

        for (int row = col + 1; row < 5; row++)
        {
            if (std::abs(matrix[row][col]) >
                std::abs(matrix[pivot][col]))
            {
                pivot = row;
            }
        }

        if (std::abs(matrix[pivot][col]) < EPSILON)
        {
            std::cout
                << "Error: Degenerate point configuration.\n";

            return;
        }

        if (pivot != col)
        {
            for (int j = 0; j < 6; j++)
            {
                std::swap(
                    matrix[col][j],
                    matrix[pivot][j]
                );
            }
        }

        double divisor = matrix[col][col];

        for (int j = col; j < 6; j++)
        {
            matrix[col][j] /= divisor;
        }

        for (int row = 0; row < 5; row++)
        {
            if (row == col)
            {
                continue;
            }

            double factor = matrix[row][col];

            for (int j = col; j < 6; j++)
            {
                matrix[row][j] -=
                    factor * matrix[col][j];
            }
        }
    }

    // Extract ellipse coefficients.
    double A = matrix[0][5];
    double B = matrix[1][5];
    double C = matrix[2][5];
    double D = matrix[3][5];
    double E = matrix[4][5];

    double determinant =
        A * C - (B * B) / 4.0;

    // Verify that the quadratic form
    // represents an ellipse.
    if (!(A > 0.0 && determinant > EPSILON))
    {
        std::cout
            << "Error: Selected points do not "
            << "produce a valid ellipse.\n";

        return;
    }

    // Calculate normalized ellipse center.
    double fittedX =
        (B * E / 2.0 - C * D)
        / (2.0 * determinant);

    double fittedY =
        (B * D / 2.0 - A * E)
        / (2.0 * determinant);

    double level =
        1.0 - (D * fittedX + E * fittedY) / 2.0;

    // Calculate eigenvalues of the
    // ellipse quadratic matrix.
    double delta = std::hypot(A - C, B);

    double high =
        (A + C + delta) / 2.0;

    if (!(high > 0.0))
    {
        std::cout << "Error: Invalid ellipse.\n";
        return;
    }

    double low = determinant / high;

    if (!(level > 0.0 && low > 0.0))
    {
        std::cout
            << "Error: Invalid ellipse axes.\n";

        return;
    }

    // Convert to canvas coordinates.
    ellipseX = meanX + fittedX * scale;
    ellipseY = meanY + fittedY * scale;

    majorAxis = scale * std::sqrt(level / low);
    minorAxis = scale * std::sqrt(level / high);

    const double PI = std::acos(-1.0);

    // Calculate the major-axis rotation.
    if (delta < 1e-12)
    {
        ellipseAngle = 0.0;
    }
    else
    {
        ellipseAngle =
            0.5 * std::atan2(B, A - C)
            + PI / 2.0;
    }

    // Validate calculated ellipse parameters.
    if (!std::isfinite(ellipseX) ||
        !std::isfinite(ellipseY) ||
        !std::isfinite(majorAxis) ||
        !std::isfinite(minorAxis) ||
        !std::isfinite(ellipseAngle) ||
        majorAxis <= 0.0 ||
        minorAxis <= 0.0)
    {
        std::cout
            << "Error: Invalid ellipse parameters.\n";

        return;
    }

    hasEllipse = true;

    double angleDegrees =
        ellipseAngle * 180.0 / PI;

    std::cout << "\n================================\n";
    std::cout << "Best-Fit Ellipse Result\n";
    std::cout << "================================\n";

    std::cout << "Selected points: "
        << selectedPoints.size() << "\n";

    std::cout << "Center: ("
        << ellipseX << ", "
        << ellipseY << ")\n";

    std::cout << "Semi-major axis: "
        << majorAxis << "\n";

    std::cout << "Semi-minor axis: "
        << minorAxis << "\n";

    std::cout << "Rotation angle: "
        << angleDegrees
        << " degrees clockwise\n";

    std::cout
        << "Ellipse generated successfully.\n";
}

// ==========================================
// DRAW CIRCLE RESULT
// ==========================================

void MyCanvas::drawCircleResult()
{
    if (!hasCircle || radius <= 0.0)
    {
        return;
    }

    int cx = static_cast<int>(
        std::round(centerX)
        );

    int cy = static_cast<int>(
        std::round(centerY)
        );

    glLineWidth(3.0f);

    drawCircle(
        cx,
        cy,
        static_cast<GLuint>(std::round(radius)),
        0, 0, 255
    );

    // Draw red boundaries only in Problem 1.
    if (currentMode == 1 &&
        hasBounds && !isDragging)
    {
        glLineWidth(1.0f);

        drawCircle(
            cx,
            cy,
            static_cast<GLuint>(
                std::round(innerRadius)
                ),
            255, 0, 0
        );

        drawCircle(
            cx,
            cy,
            static_cast<GLuint>(
                std::round(outerRadius)
                ),
            255, 0, 0
        );
    }

    glLineWidth(1.3f);
}

// ==========================================
// DRAW ELLIPSE RESULT
// ==========================================

void MyCanvas::drawEllipseResult()
{
    if (!hasEllipse)
    {
        return;
    }

    const double PI = std::acos(-1.0);
    const int segments = 180;

    double cosAngle = std::cos(ellipseAngle);
    double sinAngle = std::sin(ellipseAngle);

    glColor3ub(0, 0, 255);
    glLineWidth(3.0f);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < segments; i++)
    {
        double theta =
            2.0 * PI * i / segments;

        double localX =
            majorAxis * std::cos(theta);

        double localY =
            minorAxis * std::sin(theta);

        // Apply rotation and translation.
        double x =
            ellipseX +
            localX * cosAngle -
            localY * sinAngle;

        double y =
            ellipseY +
            localX * sinAngle +
            localY * cosAngle;

        // Convert canvas coordinates
        // to OpenGL coordinates.
        glVertex2d(
            x + 0.5,
            static_cast<double>(_height) - y + 0.5
        );
    }

    glEnd();

    glLineWidth(1.3f);
}

// ==========================================
// DISPLAY
// ==========================================

void MyCanvas::display()
{
    clear();

    if (gridPoints.empty() ||
        previousWidth != _width ||
        previousHeight != _height)
    {
        initializeGrid();
        resetCircle();
    }

    drawGrid();

    if (currentMode == 3)
    {
        drawEllipseResult();
    }
    else
    {
        drawCircleResult();
    }

    swapBuffers();
}

// ==========================================
// MOUSE BUTTON EVENTS
// ==========================================

void MyCanvas::onMouseButton(
    int button, int state, int x, int y)
{
    // Accept only the left mouse button.
    if (button != GLUT_LEFT_BUTTON)
    {
        return;
    }

    // Problems 2 and 3: Select points.
    if (currentMode == 2 || currentMode == 3)
    {
        if (state == GLUT_DOWN)
        {
            selectPoint(x, y);
        }

        refresh();
        return;
    }

    // Problem 1: Interactive circle drawing.
    if (state == GLUT_DOWN)
    {
        resetCircle();

        centerX = x;
        centerY = y;

        radius = 0.0;

        isDragging = true;
        hasCircle = true;
    }
    else if (state == GLUT_UP && isDragging)
    {
        radius = calculateDistance(
            centerX,
            centerY,
            x,
            y
        );

        isDragging = false;
        hasCircle = radius > 0.0;

        if (hasCircle)
        {
            rasterizeCircle();
        }
        else
        {
            resetCircle();
        }
    }

    refresh();
}

// ==========================================
// MOUSE DRAGGING
// ==========================================

void MyCanvas::onMouseMotion(int x, int y)
{
    if (currentMode == 1 && isDragging)
    {
        radius = calculateDistance(
            centerX,
            centerY,
            x,
            y
        );

        refresh();
    }
}

// ==========================================
// KEYBOARD EVENTS
// ==========================================

void MyCanvas::onKeyboard(
    unsigned char key, int x, int y)
{
    // These coordinates are not required.
    (void)x;
    (void)y;

    switch (key)
    {
    case 27: // ESC
        std::exit(0);
        break;

    case '1':

        currentMode = 1;
        resetCircle();

        glutSetWindowTitle(
            "Problem 1 - Circle Rasterization"
        );

        std::cout
            << "\nProblem 1 active.\n"
            << "Left-click and drag to draw.\n";

        break;

    case '2':

        currentMode = 2;
        resetCircle();

        glutSetWindowTitle(
            "Problem 2 - Best-Fit Circle"
        );

        std::cout
            << "\nProblem 2 active.\n"
            << "Select at least 3 points.\n"
            << "Press G to generate circle.\n";

        break;

    case '3':

        currentMode = 3;
        resetCircle();

        glutSetWindowTitle(
            "Bonus - Best-Fit Ellipse"
        );

        std::cout
            << "\nBonus Problem active.\n"
            << "Select at least 5 points.\n"
            << "Press G to generate ellipse.\n";

        break;

    case 'g':
    case 'G':

        if (currentMode == 2)
        {
            fitCircle();
        }
        else if (currentMode == 3)
        {
            fitEllipse();
        }
        else
        {
            std::cout
                << "Press 2 or 3 to enter "
                << "a fitting mode.\n";
        }

        break;

    case 'c':
    case 'C':

        resetCircle();

        std::cout
            << "Canvas cleared successfully.\n";

        break;

    default:
        break;
    }

    refresh();
}
