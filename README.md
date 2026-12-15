
# Ellipse Geometry Analyzer

A command-line computational geometry application written in C for analysing multiple ellipses and their spatial relationships.

## Features

- Calculate ellipse area, circumference and eccentricity.
- Support translated and rotated ellipses.
- Identify the ellipse with the largest area.
- Identify the ellipse with the greatest eccentricity.
- Determine whether a given point lies inside an ellipse.
- Approximate the shortest point-to-boundary distance using 360-point sampling.
- Compare the areas of two selected ellipses.
- Perform basic input validation.

## Technologies and Concepts

- C Programming
- Structures and Arrays
- Modular Programming
- Computational Geometry
- Coordinate Transformations
- Trigonometric Functions
- Numerical Approximation

## Compilation

Compile the program using Clang:

```bash
clang -Wall -Wextra main.c ellipse.c -o conic -lm
```

## Usage

Run the program:

```bash
./conic
```

Enter the following information:

1. Number of ellipses (1–100).
2. Centre coordinates, semi-major axis, semi-minor axis
   and rotation angle in degrees for each ellipse.
3. Coordinates of the query point.
4. Numbers of the two ellipses to compare.

The semi-major axis must be greater than or equal to
the semi-minor axis, and both must be positive.

## Example Input

```text
3
0 0 5 3 0
10 0 4 2 30
0 10 3 3 0
0 0
1 2
```

## Example Output

```text
Ellipse 1: area=47.124 circumference=25.527 eccentricity=0.800
Ellipse 2: area=25.133 circumference=19.377 eccentricity=0.866
Ellipse 3: area=28.274 circumference=18.850 eccentricity=0.000
Largest area: ellipse 1
Greatest eccentricity: ellipse 2
Point (0.000, 0.000) is inside: 1
Closest boundary among ellipses not containing the point: ecllipse 2
Ellipse 1 has a larger area than ellipse 2
```

## Mathematical Methods

- Standard ellipse area and eccentricity formulas.
- Ramanujan's approximation for ellipse circumference.
- Coordinate rotation for point containment detection.
- Parametric boundary sampling for distance approximation.

## Limitations

- Command-line interface only.
- Boundary distances are numerical approximations.
- Floating-point comparisons may be affected by rounding.
- Further testing and refinement are planned.

## Author

Ziye Sun

Computer Science undergraduate at University College Dublin (UCD).

## License

This project is licensed under the MIT License.
