# VecNd

A single-header, **N-dimensional vector math library** for C++17.  
No dependencies, no build system — just drop `VecNd.h` into your project and go.

---

## Features

- **Truly N-dimensional** — works with 1D, 2D, 3D or any arbitrary dimensionality at compile time
- **Generic scalar type** — `int`, `float`, `double`, `uint32_t`, … any arithmetic type
- **Header-only** — zero build overhead, zero dependencies
- **`constexpr` everywhere** — most operations are evaluated at compile time when possible
- **Full operator set** — arithmetic, bitwise, comparison, compound-assignment, unary
- **Implicit cross-type conversion** — freely cast between dimensions and scalar types
- **Optional `bx` integration** — rotation helpers when [bgfx/bx](https://github.com/bkaradzic/bx) is detected

---

## Requirements

| Requirement | Version |
|---|---|
| C++ standard | **C++17** or later |
| Compiler | GCC 7+, Clang 5+, MSVC 2017+ |
| Dependencies | None *(bx is optional)* |

---

## Installation

VecNd is a single header file. Just copy it into your project:

```
your_project/
└── include/
    └── VecNd.h   ← drop it here
```

Then include it:

```cpp
#include "VecNd.h"
```

---

## Quick Start

```cpp
#include "VecNd.h"
using namespace gd;

int main() {
    vf2d a(3.0f, 4.0f);
    vf2d b(1.0f, 2.0f);

    vf2d sum  = a + b;           // (4, 6)
    vf2d scaled = a * 2.0f;      // (6, 8)
    float len = a.mag();         // 5.0
    vf2d  n   = a.norm();        // normalized
    float d   = a.dot(b);        // dot product

    vf3d cross = vf3d(1,0,0).cross(vf3d(0,1,0)); // (0, 0, 1)
}
```

---

## Type Aliases

The library provides convenient pre-defined aliases inside the `gd` namespace.

### Template aliases

```cpp
template<typename T> using vector1d = vectornd<1, T>;
template<typename T> using vector2d = vectornd<2, T>;
template<typename T> using vector3d = vectornd<3, T>;
```

### Concrete aliases

| Alias | Type | Description |
|---|---|---|
| `vi1d` | `vector1d<int32_t>` | 1D integer vector |
| `vu1d` | `vector1d<uint32_t>` | 1D unsigned integer vector |
| `vf1d` | `vector1d<float>` | 1D float vector |
| `vd1d` | `vector1d<double>` | 1D double vector |
| `vi2d` | `vector2d<int32_t>` | 2D integer vector |
| `vu2d` | `vector2d<uint32_t>` | 2D unsigned integer vector |
| `vf2d` | `vector2d<float>` | 2D float vector |
| `vd2d` | `vector2d<double>` | 2D double vector |
| `vi3d` | `vector3d<int32_t>` | 3D integer vector |
| `vu3d` | `vector3d<uint32_t>` | 3D unsigned integer vector |
| `vf3d` | `vector3d<float>` | 3D float vector |
| `vd3d` | `vector3d<double>` | 3D double vector |

For any other combination, use the primary template directly:

```cpp
gd::vectornd<5, double> v5(1.0, 2.0, 3.0, 4.0, 5.0);
```

---

## Constructors

```cpp
vectornd()                     // zero-initialize all components
vectornd(T x, T y, ...)        // per-component (exact N arguments required)
vectornd(T scalar)             // explicit broadcast: fill all components with scalar
```

```cpp
vf3d zero;                     // (0, 0, 0)
vf3d point(1.0f, 2.0f, 3.0f); // (1, 2, 3)
vf3d ones(1.0f);               // explicit: (1, 1, 1)
```

---

## Direction Constants

Static factory methods for common direction vectors. Only meaningful for the corresponding dimensionality (enforced at compile time via `if constexpr`).

```cpp
vf3d::right()   // ( 1,  0,  0)
vf3d::left()    // (-1,  0,  0)
vf3d::up()      // ( 0,  1,  0)
vf3d::down()    // ( 0, -1,  0)
vf3d::forward() // ( 0,  0,  1)
vf3d::back()    // ( 0,  0, -1)
```

---

## Component Access

Named accessors and index operators:

```cpp
vf3d v(1, 2, 3);

v.x()   // 1.0f  — also available: y(), z(), w() (w() requires N > 3)
v[0]    // 1.0f  — index operator
v.v     // underlying std::array<T, N>
v.a()   // copy of the underlying array
```

Implicit conversion to a raw pointer is also available, enabling direct use with C APIs (e.g. OpenGL):

```cpp
glUniform3fv(loc, 1, v); // implicit T* conversion
```

---

## Math Methods

### Magnitude & Normalization

```cpp
float m2 = v.mag2();   // squared magnitude (no sqrt, stays constexpr)
float m  = v.mag();    // magnitude
vf3d  n  = v.norm();   // unit vector (returns zero vector if magnitude is 0)
```

### Dot & Cross Product

```cpp
float d = a.dot(b);    // dot product, all dimensions

// 2D cross: returns a scalar (the Z component of the 3D cross)
float c2 = a.cross(b);

// 3D cross: returns a vector
vf3d  c3 = a.cross(b);
```

### Interpolation & Geometry

```cpp
vf3d lerped   = a.lerp(b, 0.5);          // linear interpolation at t=0.5
vf3d reflected = v.reflect(normal);       // reflection around a normal
```

### Component-wise Operations

```cpp
vf3d fl = v.floor();             // component-wise floor
vf3d cl = v.ceil();              // component-wise ceil
vf3d mx = a.max(b);              // component-wise maximum
vf3d mn = a.min(b);              // component-wise minimum
vf3d cl = v.clamp(min_v, max_v); // component-wise clamp
```

---

## Operators

### Arithmetic

All operators work **vector ↔ vector** and **vector ↔ scalar** (both sides), and return a new vector with the promoted scalar type.

```cpp
a + b      a + s      s + a
a - b      a - s      s - a
a * b      a * s      s * a    // component-wise multiplication
a / b      a / s      s / a
a % b      a % s      s % a    // uses std::fmod for floating-point types
```

### Compound Assignment

```cpp
a += b;  a += s;
a -= b;  a -= s;
a *= b;  a *= s;
a /= b;  a /= s;
a %= b;  a %= s;
```

### Bitwise *(integral types only)*

```cpp
a & b    a & s    s & a    // AND
a | b    a | s    s | a    // OR
a ^ b    a ^ s    s ^ a    // XOR
a << b   a << s   s << a   // left shift
a >> b   a >> s   s >> a   // right shift
~a                          // bitwise NOT
```

Compound bitwise assignment (`&=`, `|=`, `^=`, `<<=`, `>>=`) are also available.

> Attempting bitwise operations on floating-point vectors will produce a `static_assert` compile error.

### Comparison

```cpp
a == b    a != b
a <  b    a >  b    a <= b    a >= b
```

The ordering operators use **lexicographic order with the last dimension as most significant**, making vectors suitable as keys in sorted containers like `std::map` or `std::set`.

### Unary

```cpp
+a    // identity
-a    // negation (multiplies by -1)
~a    // bitwise NOT (integral types only)
```

### Stream Output

```cpp
std::cout << v;   // prints: (x, y, z)
// or
std::string s = v.str(); // "(x, y, z)"
```

---

## Type Conversion

Vectors can be implicitly converted between different dimensions and scalar types. When converting to a higher dimension, the extra components are zero-initialized; when converting to a lower dimension, the extra components are truncated.

```cpp
vf3d v3(1.0f, 2.0f, 3.0f);

vi3d as_int   = (vi3d)v3;    // float → int
vf2d shrunk   = (vf2d)v3;    // 3D → 2D: (1, 2)
vd3d as_dbl   = (vd3d)v3;    // float → double
```

---

## Iteration

`vectornd` supports range-based for loops:

```cpp
vf3d v(1, 2, 3);
for (float c : v) {
    std::cout << c << "\n";
}
```

---

## Optional: `bx` Rotation Helpers

If [bgfx/bx](https://github.com/bkaradzic/bx) is present and `<bx/math.h>` is found, the macro `GD_VEC_USE_BX` is defined and rotation methods become available:

```cpp
vf3d v(1, 0, 0);

vf3d rx  = v.rotX(angle);               // rotate around X axis
vf3d ry  = v.rotY(angle);               // rotate around Y axis
vf3d rz  = v.rotZ(angle);               // rotate around Z axis

vf3d xyz = v.rotXYZ(ax, ay, az);        // Euler rotation XYZ order
vf3d zyx = v.rotZYX(ax, ay, az);        // Euler rotation ZYX order

// Convenience two-axis rotation helpers
vf3d rxy = v.rotXY(ax, ay);
vf3d rxz = v.rotXZ(ax, az);
vf3d ryz = v.rotYZ(ay, az);
// ... and more
```

These methods are only compiled in when `bx` is detected; no manual configuration is required.

---

## Full Example

```cpp
#include <iostream>
#include "VecNd.h"
using namespace gd;

int main() {
    // Construction
    vf3d a(1, 0, 0);
    vf3d b(0, 1, 0);

    // Arithmetic
    std::cout << a + b << "\n";           // (1, 1, 0)
    std::cout << a * 3.0f << "\n";        // (3, 0, 0)

    // Math
    std::cout << a.dot(b) << "\n";        // 0
    std::cout << a.cross(b) << "\n";      // (0, 0, 1)
    std::cout << a.mag() << "\n";         // 1
    std::cout << a.norm() << "\n";        // (1, 0, 0)

    // Interpolation
    vf3d mid = a.lerp(b, 0.5f);
    std::cout << mid << "\n";             // (0.5, 0.5, 0)

    // Reflection
    vf3d incident(1, -1, 0);
    vf3d normal(0, 1, 0);
    std::cout << incident.reflect(normal) << "\n"; // (1, 1, 0)

    // Direction constants
    std::cout << vf3d::forward() << "\n"; // (0, 0, 1)

    // Type conversion
    vi3d as_int = (vi3d)vf3d(1.9f, 2.1f, 3.7f);
    std::cout << as_int << "\n";          // (1, 2, 3)

    // Bitwise (integral types)
    vi2d bits(0b1010, 0b1100);
    std::cout << (bits & 0b1111) << "\n"; // (10, 12)
    std::cout << (bits << 1) << "\n";     // (20, 24)

    // Clamp
    vf2d v(-1.5f, 2.5f);
    std::cout << v.clamp(vf2d(0,0), vf2d(1,1)) << "\n"; // (0, 1)

    // Use as sorted map key
    std::map<vi2d, std::string> grid;
    grid[{0, 0}] = "origin";
    grid[{1, 0}] = "right";

    return 0;
}
```

---

## API Reference Summary

| Member | Description |
|---|---|
| `x()`, `y()`, `z()`, `w()` | Named component accessors |
| `operator[]` | Index accessor |
| `mag2()` | Squared magnitude |
| `mag()` | Magnitude (Euclidean length) |
| `norm()` | Normalized (unit) vector |
| `dot(v)` | Dot product |
| `cross(v)` | Cross product (scalar for 2D, vector for 3D) |
| `floor()` | Component-wise floor |
| `ceil()` | Component-wise ceil |
| `min(v)` | Component-wise minimum |
| `max(v)` | Component-wise maximum |
| `clamp(mn, mx)` | Component-wise clamp |
| `lerp(v, t)` | Linear interpolation |
| `reflect(n)` | Reflection around a normal |
| `str()` | String representation `"(x, y, z)"` |
| `right/left/up/down/forward/back()` | Direction constants (static) |
| `rotX/Y/Z`, `rotXYZ`, … | Rotation helpers *(requires bx)* |

---

## License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.
