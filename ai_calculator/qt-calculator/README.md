# Qt Calculator

This project is a simple calculator application built using the Qt framework. It features a graphical user interface (GUI) that allows users to perform basic arithmetic operations.

## Project Structure

```
qt-calculator
├── src
│   ├── main.cpp          # Entry point of the application
│   ├── calculator.cpp    # Implementation of the Calculator class
│   ├── calculator.h      # Declaration of the Calculator class
│   └── calculator.ui     # UI layout designed with Qt Designer
├── CMakeLists.txt        # CMake configuration file
└── README.md             # Project documentation
```

## Requirements

- Qt 5 or higher
- CMake

## Building the Project

1. Clone the repository or download the project files.
2. Open a terminal and navigate to the project directory.
3. Create a build directory:
   ```
   mkdir build
   cd build
   ```
4. Run CMake to configure the project:
   ```
   cmake ..
   ```
5. Build the project:
   ```
   make
   ```

## Running the Application

After building the project, you can run the calculator application with the following command:
```
./qt-calculator
```

## Features

- Basic arithmetic operations: addition, subtraction, multiplication, and division.
- User-friendly interface with buttons for each operation.
- Responsive design that adapts to different screen sizes.

## License

This project is licensed under the MIT License. See the LICENSE file for more details.