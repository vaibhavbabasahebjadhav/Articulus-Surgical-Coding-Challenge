
# Articulus Surgical - Software Testing Report

## Candidate Details

Name: Vaibhav Jadhav
Position: Software Engineer Intern
Project: C++ Coding Challenge
Testing Date: 14 December 2026

## 1. Testing Objective

The objective of testing is to verify the
functionality, accuracy, numerical stability,
user interaction and error handling of the
implemented geometric algorithms.

The application consists of three modules:

1. Circle Rasterization
2. Best-Fit Circle
3. Best-Fit Ellipse (Bonus Problem)

## 2. Testing Environment

- Operating System: Windows
- IDE: Microsoft Visual Studio 2026
- Programming Language: C++
- Graphics Library: OpenGL and GLUT
- Platform: Win32
- Build Configuration: Debug
- Platform Toolset: v145
- Testing Method: Manual Functional Testing

## 3. Test Cases

### 3.1 General Application Testing

| Test ID | Test Case | Expected Result | Status |
|---------|-----------|-----------------|--------|
| TC01 | Build solution | Successful compilation | Pass |
| TC02 | Launch application | Application opens successfully | Pass |
| TC03 | Grid generation | Display 20 x 20 grid | Pass |
| TC04 | Press key 1 | Circle rasterization mode opens | Pass |
| TC05 | Press key 2 | Best-fit circle mode opens | Pass |
| TC06 | Press key 3 | Best-fit ellipse mode opens | Pass |
| TC07 | Press C | Canvas is cleared | Verify |
| TC08 | Press ESC | Application closes | Verify |

### 3.2 Problem 1 - Circle Rasterization

| Test ID | Test Case | Expected Result | Status |
|---------|-----------|-----------------|--------|
| TC09 | Left mouse click | Circle center is initialized | Pass |
| TC10 | Mouse dragging | Circle radius changes | Pass |
| TC11 | Release mouse button | Circle is generated | Pass |
| TC12 | Grid point selection | Nearby circumference points are selected | Pass |
| TC13 | Inner boundary | Inner red circle is displayed | Pass |
| TC14 | Outer boundary | Outer red circle is displayed | Pass |
| TC15 | Different circle sizes | Rasterization updates correctly | Verify |

### 3.3 Problem 2 - Best-Fit Circle

| Test ID | Test Case | Expected Result | Status |
|---------|-----------|-----------------|--------|
| TC16 | Select grid points | Selected points turn blue | Pass |
| TC17 | Deselect a point | Point returns to gray | Verify |
| TC18 | Generate fitted circle | Blue fitted circle is displayed | Pass |
| TC19 | Fewer than 3 points | Error message is displayed | Verify |
| TC20 | Collinear points | Invalid configuration is rejected | Verify |
| TC21 | Circle parameters | Center and radius are printed | Verify |
| TC22 | RMS fitting error | RMS error is printed in console | Verify |

### 3.4 Bonus Problem - Best-Fit Ellipse

| Test ID | Test Case | Expected Result | Status |
|---------|-----------|-----------------|--------|
| TC23 | Select ellipse points | Selected points turn blue | Pass |
| TC24 | Generate fitted ellipse | Blue ellipse is displayed | Pass |
| TC25 | Horizontal ellipse | Horizontal ellipse is generated | Verify |
| TC26 | Vertical ellipse | Vertical ellipse is generated | Verify |
| TC27 | Rotated ellipse | Rotated ellipse is generated | Verify |
| TC28 | Fewer than 5 points | Error message is displayed | Verify |
| TC29 | Collinear points | Invalid configuration is rejected | Verify |
| TC30 | Ellipse center | Center coordinates are printed | Verify |
| TC31 | Ellipse axes | Semi-major and semi-minor axes are printed | Verify |
| TC32 | Rotation angle | Rotation angle is printed | Verify |

## 4. Testing Summary

All three application modes were implemented
and manually tested for their main functionality.

The application successfully demonstrated:

- Interactive grid generation.
- Circle rasterization.
- Least-squares circle fitting.
- Algebraic least-squares ellipse fitting.
- Graphical visualization of fitted shapes.

Detailed test results are recorded in the
test case tables.

## 5. Known Limitations

- Circle and ellipse fitting require suitably
  distributed input points.

- Poorly distributed or degenerate points may
  result in an invalid fitting configuration.

- Ellipse fitting uses algebraic least squares
  followed by ellipse validity checks.

- A valid ellipse is not guaranteed for every
  possible noisy point configuration.

- Testing was performed manually.

## 6. Screenshot Evidence

Application output screenshots are included
in the Screenshots folder.

The screenshots demonstrate the graphical
output of the implemented algorithms.

## 7. Conclusion

The main functionality of Circle Rasterization,
Best-Fit Circle and Best-Fit Ellipse was
successfully demonstrated in the local
development environment.

The application integrates computational
geometry, numerical methods and interactive
computer graphics using C++ and OpenGL.

## Tested By

Vaibhav Jadhav
B.E. - Automation and Robotics Engineering
