
# Articulus Surgical - C++ Coding Challenge

## Candidate Details

- Name: Vaibhav Jadhav
- Position: Software Engineer Intern
- Programming Language: C++
- IDE: Microsoft Visual Studio 2026
- Graphics Library: OpenGL and GLUT

## 1. Project Overview

This project implements interactive geometric
algorithms using C++ and OpenGL.

The application provides a 20 x 20 interactive
grid and supports three operating modes:

1. Circle Rasterization
2. Best-Fit Circle
3. Best-Fit Ellipse (Bonus Problem)

The user can switch between these modes using
keyboard controls.

## 2. Technologies Used

- C++
- OpenGL
- GLUT
- Microsoft Visual Studio
- C++ Standard Template Library
- Numerical Linear Algebra
- Least-Squares Fitting
- Gaussian Elimination

## 3. Problem 1 - Circle Rasterization

### Objective

Draw a circle interactively and identify grid
points that lie close to its circumference.

### Implementation

- Generate a 20 x 20 grid.
- Capture the circle center using a mouse click.
- Calculate the radius through mouse dragging.
- Calculate the Euclidean distance between the
  circle center and each grid point.
- Select points within half the grid spacing
  from the circle circumference.
- Calculate the minimum and maximum distances
  among the selected points.
- Display the inner and outer boundary circles.

### Mathematical Approach

Euclidean distance:

d = sqrt((x - cx)^2 + (y - cy)^2)

A grid point is selected when:

|d - r| <= gridSpacing / 2

Inner radius = Minimum selected point distance

Outer radius = Maximum selected point distance

### Output

- Original circle: Blue
- Selected grid points: Blue
- Unselected grid points: Gray
- Inner and outer boundary circles: Red

## 4. Problem 2 - Best-Fit Circle

### Objective

Calculate and display a circle that fits a set
of user-selected grid points.

### Implementation

- Allow users to select and deselect grid points.
- Require at least three selected points.
- Calculate the centroid of the selected points.
- Normalize coordinates for numerical stability.
- Construct the least-squares normal equations.
- Solve the equations using Gaussian elimination
  with partial pivoting.
- Calculate the circle center and radius.
- Convert the results back to canvas coordinates.
- Render the fitted circle.
- Calculate the RMS radial fitting error.

### Mathematical Approach

Normalized circle equation:

u^2 + v^2 + A*u + B*v + C = 0

Circle center:

cx = -A / 2

cy = -B / 2

Circle radius:

r = sqrt(cx^2 + cy^2 - C)

The calculated center and radius are converted
from normalized coordinates to canvas coordinates.

### Error Handling

- Insufficient selected points.
- Collinear point configurations.
- Singular linear systems.
- Invalid circle parameters.

## 5. Bonus Problem - Best-Fit Ellipse

### Objective

Calculate and display an ellipse that fits a
set of user-selected grid points.

### Implementation

- Require at least five suitably positioned points.
- Calculate the centroid of the selected points.
- Normalize the coordinates.
- Construct a five-variable least-squares system.
- Solve the system using Gaussian elimination.
- Validate the quadratic form.
- Calculate the ellipse center.
- Calculate the eigenvalues of the quadratic form.
- Determine the semi-major and semi-minor axes.
- Calculate the ellipse rotation angle.
- Render the ellipse using OpenGL GL_LINE_LOOP.

### Mathematical Approach

Normalized conic equation:

A*u^2 + B*u*v + C*v^2 + D*u + E*v = 1

Ellipse validity condition:

A > 0

A*C - B^2/4 > 0

The center is calculated by solving the
stationary-point equations of the quadratic form.

The eigenvalues of the quadratic matrix are
used to calculate the ellipse axes.

The parametric ellipse equation is:

x(t) = cx + a*cos(t)*cos(theta)
           - b*sin(t)*sin(theta)

y(t) = cy + a*cos(t)*sin(theta)
           + b*sin(t)*cos(theta)

Where:

- cx, cy: Ellipse center
- a: Semi-major axis
- b: Semi-minor axis
- theta: Rotation angle
- t: Parametric angle

### Supported Ellipse Orientations

- Horizontal ellipse
- Vertical ellipse
- Rotated ellipse
- Nearly circular ellipse

### Error Handling

- Insufficient selected points.
- Degenerate point configurations.
- Singular linear systems.
- Invalid quadratic forms.
- Invalid ellipse parameters.

### Limitations

The implementation uses algebraic least-squares
fitting followed by ellipse validation.

Noisy or poorly distributed point configurations
may produce an invalid conic and be rejected.

The algorithm does not guarantee a valid ellipse
for every possible point configuration.

## 6. Application Controls

| Input | Function |
|-------|----------|
| 1 | Circle Rasterization |
| 2 | Best-Fit Circle |
| 3 | Best-Fit Ellipse |
| G | Generate fitted circle or ellipse |
| C | Clear the canvas |
| ESC | Exit application |
| Left Mouse Click | Select or deselect points |
| Left Mouse Drag | Draw circle in Problem 1 |

## 7. Project Files

- main.cpp
  Application entry point and initialization.

- Canvas.h
  Base canvas class declarations.

- Canvas.cpp
  OpenGL rendering and event handling.

- MyCanvas.h
  Geometric algorithm declarations and variables.

- MyCanvas.cpp
  Grid generation, circle rasterization,
  circle fitting and ellipse fitting.

- Assignment.sln
  Visual Studio solution file.

- Screenshots/
  Application output screenshots.

## 8. Build and Execution Instructions

### Prerequisites

- Microsoft Visual Studio
- Desktop Development with C++ workload
- Windows SDK
- OpenGL and GLUT dependencies

### Build Instructions

1. Extract the submitted project folder.
2. Open Assignment.sln in Visual Studio.
3. Select the Debug configuration.
4. Select the Win32 platform.
5. Build the solution using Ctrl + Shift + B.
6. Run the application using F5.
7. Use keyboard controls to switch between modes.

The project was developed using the Visual Studio
v145 platform toolset.

## 9. Testing

The application was manually tested for the
following functionality:

- Grid generation
- Interactive circle drawing
- Circle rasterization
- Point selection and deselection
- Best-fit circle generation
- Best-fit ellipse generation
- Horizontal ellipse fitting
- Vertical ellipse fitting
- Rotated ellipse fitting
- Canvas clearing
- Keyboard mode switching

## 10. Key Features

- Interactive graphical user interface.
- Dynamic 20 x 20 grid.
- Three geometric algorithm modes.
- Coordinate normalization.
- Gaussian elimination with partial pivoting.
- Circle and ellipse parameter calculation.
- Numerical validity checks.
- Console-based result reporting.
- No additional numerical fitting libraries.

## 11. Conclusion

This project demonstrates the implementation of
interactive computational geometry algorithms,
numerical methods and computer graphics using C++.

The application integrates circle rasterization,
least-squares circle fitting and ellipse fitting
within a single OpenGL-based interface.

## Author

Vaibhav Jadhav

B.E. - Automation and Robotics Engineering
