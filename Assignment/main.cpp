
#include "MyCanvas.h"

int main(int argc, char** argv)
{
    // Initialize GLUT
    glutInit(&argc, argv);

    // Create the application window
    MyCanvas* canvas = new MyCanvas();

    canvas->create(
        600,
        600,
        "Articulus Surgical - C++ Coding Challenge"
    );

    // Start the GLUT event loop
    glutMainLoop();

    return 0;
}
