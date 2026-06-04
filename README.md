\# Raymarcher in C++



A raymarcher implemented from scratch in C++.

Renders 3D scenes using signed distance functions (SDFs)

instead of traditional polygon meshes.



\## What it does

Marches rays through a scene defined by mathematical distance

functions, producing 3D renders without any geometry.

Output is a PPM image file.



\## Build

```bash

g++ test.cpp -o raymarcher

./raymarcher >> out.ppm

```

Output is saved as `out.ppm`.

