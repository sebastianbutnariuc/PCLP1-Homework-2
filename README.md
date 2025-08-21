# Pointers in 3D – Chunk Manipulation Simulator

## Project Description

This project is an implementation of **Homework 2 – Pointers in 3D** (CS Open CourseWare).
The goal is to manipulate **3D matrices of blocks (chunks)** in a Minecraft-inspired environment. Each block is represented by a `char` value and stored dynamically using triple pointers (`char***`).

The assignment practices:

* Advanced use of **pointers** and **dynamic memory allocation**.
* Implementing geometric operations in **3D space** (cuboids, spheres, shells).
* Transformations (rotations, gravity).
* Compression using **run-length encoding (RLE)**.
* Ensuring **memory safety** (Valgrind compliance).

---

## Tasks Overview

### **Part A – Generation**

* **Task 1 (4p): Place Block** → Insert a block at `(x,y,z)` if within bounds.
* **Task 2 (6p): Fill Cuboid** → Fill a rectangular cuboid defined by two opposite corners.
* **Task 3 (6p): Fill Sphere** → Fill all positions strictly inside a sphere of given center & radius.

### **Part B – Processing**

* **Task 4 (6p): Block Shell** → Surround every `target_block` with `shell_block`.
* **Task 5 (8p): Fill in XZ Plane** → Spread a block in the `xOz` plane from `(x,y,z)`, traversing only through identical blocks.
* **Task 6 (10p): Flood Fill in Space** → Spread a block in full 3D space from `(x,y,z)`.

### **Part C – Transformations**

* **Task 7 (8p): Rotate around Y axis** → Rotate the chunk by 90° around Oy (top view).
* **Task 8 (12p): Apply Gravity** → Drop connected bodies of blocks until they reach the base or another body. Remove empty air layers above.

### **Part D – Compression**

* **Task 9 (10p): Encode (RLE)** → Compress chunk data with run-length encoding into `unsigned char*`.
* **Task 10 (10p): Decode (RLE)** → Reconstruct the 3D chunk from its RLE representation.
* **Task 11 (10p): Valgrind** → No memory leaks; full points only if tasks 7–10 are correct.

---

## Input / Output

* Each function operates directly on a **dynamically allocated chunk** (`char***`).
* Input values (coordinates, dimensions, blocks) are passed as parameters.
* Output is the modified chunk or compressed vector, depending on the task.

---

## Constraints

* Blocks are encoded as:

  * `0 = air`
  * `1 = grass`
  * `2 = wood`
  * `3 = stone`
* Chunk dimensions are provided as `(width, height, depth)`.
* Memory must be allocated **only as needed** and **freed properly**.
* Invalid coordinates must be ignored gracefully.

---

## Build & Run

Compile with:

```bash
make
```

Run the program:

```bash
./build/main
```

For memory checks:

```bash
valgrind --tool=memcheck --leak-check=full ./build/main
```

---

## Repository Structure

```
.
├── libchunk/        # Core implementation (chunk_gen.c, chunk_process.c, ...)
├── src/             # Main runner (main.c)
├── Makefile         # Build file
└── README.md        # Project description (this file)
```

---

## Coding Style & Validation

* Follow [Cpp Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines).
* Fix all `-Wall` warnings.
* Use the provided **local checker** to validate functionality.

---

## Grading

* Part A: 16p
* Part B: 24p
* Part C: 20p
* Part D: 30p
* Valgrind: 10p
* **Total: 100p**

# Copyright Notice

This project was developed as part of CS Open CourseWare – Programming Assignments (UPB).
Minecraft is a trademark of Mojang Studios.
This assignment contains references to Minecraft-like concepts (blocks, chunks) strictly for educational purposes.
The project is not affiliated with, endorsed by, or associated with Mojang Studios or Microsoft.
All rights to the original game and its assets belong to Mojang Studios / Microsoft.
The implementation in this repository is original student work created solely for academic use.
