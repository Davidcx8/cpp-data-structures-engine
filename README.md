<div align="center">
  <h1>🚀 C++ Data Structures Engine</h1>
  <p><b>From basic memory pointers to a 3D Graphics Engine</b></p>
  
  <p>
    A showcase of custom-built data structures in C++, demonstrating raw memory management, algorithmic efficiency, and real-world applications without relying on the Standard Template Library (STL).
  </p>
</div>

<br/>

## 🧠 The Architecture

This repository is a journey through memory manipulation and low-level software design. Each module tackles a specific data structure and applies it to a practical, tangible problem:

| Module | Data Structure | Core Application |
| :--- | :--- | :--- |
| **[`01-TicTacToe`](./01-TicTacToe)** | Matrices / 2D Arrays | Game logic & state evaluation |
| **[`02-ListaCompras`](./02-ListaCompras)** | Singly Linked List | Memory-safe inventory management with Undo/Redo & JSON export |
| **[`03-PilaBiblioteca`](./03-PilaBiblioteca)** | Stack (LIFO) | Book history & tracking system |
| **[`04-AgendaContactos`](./04-AgendaContactos)** | Dynamic Arrays / Pointers | Fast access contact book |
| **[`05-VelloneraCanciones`](./05-VelloneraCanciones)** | Circular / Doubly Linked List | Media player logic (Next/Prev track) |
| **[`06-ArbolGenealogico`](./06-ArbolGenealogico)** | Tree / Node Graphs | Hierarchical relationships & recursion |
| **[`07-ProyectoFinal_MotorGrafico`](./07-ProyectoFinal_MotorGrafico)** | Linked List + OpenGL | **A 3D Engine.** Dynamically spawning and destroying 3D objects in real-time memory. |

<br/>

## ⚡ Quick Start

Every module is fully independent and can be compiled using a standard `g++` compiler or `make`. 

To compile and run any module manually:
```bash
# Navigate to the module
cd 02-ListaCompras

# Compile all source files
g++ -Wall -g3 *.cpp -o app

# Run
./app
```
*(If you use VS Code, press `Ctrl + Shift + B` in any folder to trigger the build task).*

## 🛠️ Tech Stack & Skills Displayed

- **Language:** `C++11` (Raw pointers, memory allocation `new`/`delete`).
- **Graphics:** `OpenGL`, `GLFW`, `GLEW` (used in the 3D Engine).
- **Core Concepts:** Big O Time Complexity, Object-Oriented Programming (OOP), Data Persistence (File I/O).
- **Tooling:** Makefiles, GCC/MinGW.

<hr/>

<div align="center">
  <i>Built with C++ to understand how machines really think.</i>
</div>
