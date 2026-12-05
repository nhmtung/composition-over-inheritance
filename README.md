# Assignment: Composition over Inheritance

- **Student:** Ngô Huy Mạnh Tùng
- **Student ID:** 25120152

## Project Structure

```text
Composition-over-inheritance/
├── Composition_over_inheritance_assignment.md   # Assignment specification
├── Report.md                                    # Main report
├── Makefile                                     # Build & run automation
├── README.md                                    # Project documentation
├── docs/                                        # Reference materials
└── src/
    ├── Example1_FileSystem/                     # Example 1: File System (FS, Disk, Folder, File, Shortcut)
    │   ├── fs.h
    │   ├── fs.cpp
    │   └── main.cpp
    └── Example2_Employee/                       # Example 2: Employee Management (Company, Employee, Engineer, Manager)
        ├── include/
        │   ├── company.h
        │   ├── employee.h
        │   ├── engineer.h
        │   └── manager.h
        └── src/
            ├── company.cpp
            ├── employee.cpp
            ├── engineer.cpp
            ├── manager.cpp
            └── main.cpp
```

## Build & Run

### Using `Makefile`
```bash
# Build both examples
make

# Run Example 1 (File System)
make run-ex1

# Run Example 2 (Employee Management)
make run-ex2

# Run both examples
make run

# Remove build artifacts
make clean
```

### Using `g++` directly
```bash
# Example 1: File System
g++ -std=c++17 -Wall -Wextra src/Example1_FileSystem/main.cpp src/Example1_FileSystem/fs.cpp -o ex1.exe
./ex1.exe

# Example 2: Employee Management
g++ -std=c++17 -Wall -Wextra -Isrc/Example2_Employee/include src/Example2_Employee/src/*.cpp -o ex2.exe
./ex2.exe
```
