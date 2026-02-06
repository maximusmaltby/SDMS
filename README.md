# SDMS (Simple Database Management System)

**SDMS** is a C++ desktop application designed to facilitate connections to various database server types through a graphical user interface. The application utilizes the Qt framework for the frontend and the SQLAPI++ library for backend database operations.

## Features

* **Graphical User Interface**: A user-friendly navigation flow consisting of a start screen, server selection, and login interface.
* **Multi-Database Support**: Capable of connecting to multiple database types, including:
    * MySQL
    * Oracle
    * SQL Server
* **Connection Management**: Validates credentials (server, database name, username, and password) and provides feedback on connection success or failure.
* **Schema Management Utilities**: Includes backend logic for creating and deleting tables with basic schemas (ID and Name columns).

## Technical Stack

* **Language**: C++
* **GUI Framework**: Qt (Widgets module)
* **Database Library**: SQLAPI++ (used for cross-platform database connectivity)

## Project Structure

The project is organised into distinct modules handling UI, navigation, and logic:

* **`MainWindow`**: The main entry container that manages screen navigation using a stacked widget architecture.
* **`start`**: The initial welcome screen.
* **`serverselection`**: Handles the user choice between supported database types (MySQL, Oracle, SQL Server).
* **`login`**: Collects user credentials and initiates the connection attempt.
* **`DatabaseConnector`**: A wrapper class that manages the `SQLAPI++` connection object and handles specific connection strings for different vendors.
* **`TableManager`**: A utility class encapsulating SQL commands to `CREATE` or `DROP` tables programmatically.

## Getting Started

### Prerequisites

To build and run this project, you will need:

* A C++ Compiler (GCC, MSVC, or Clang).
* **Qt Framework** (Development libraries).
* **SQLAPI++ Library**: You must have the SQLAPI++ headers and binaries linked to your project to handle `SAConnection` and `SACommand` objects.

### Building

1.  Download the SQLAPI++ library and ensure the sqlapi folder is in the project's root directory.
2.  Ensure Qt and SQLAPI++ are properly configured in your environment.
3.  Open the project file (`CMakeLists.txt`) in Qt Creator or your preferred IDE.
4.  Link the SQLAPI++ library in your build configuration.
5.  Compile and run.

## Usage

1.  **Launch**: Run the application to see the Start screen. Click "Continue" to proceed.
2.  **Select Server**: Choose your target database engine (MySQL, Oracle, or SQL Server) from the selection menu.
3.  **Connect**: Enter your Server address, Database name, Username, and Password. Click "Connect" to verify the connection.
    * *Success*: A message box will confirm "Connected to database successfully".
    * *Failure*: A critical error message will appear if the connection is rejected.