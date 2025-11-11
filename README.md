# PLM (Product Lifecycle Management) Simulation

A comprehensive C++ application that simulates Product Lifecycle Management operations including product versioning, Bill of Materials (BOM) management, and change request workflows.

## 🚀 Features

- **Product Management**: Create and manage products with unique IDs and versions
- **Version Control**: Track multiple versions of products with metadata
- **BOM Management**: Handle Bill of Materials for each product version
- **Change Request Workflow**: Complete CR lifecycle (create, approve, reject)
- **Data Persistence**: File-based storage system with automatic serialization
- **Interactive CLI**: User-friendly command-line interface

## 📋 Requirements

- C++17 compatible compiler (g++, clang++, MSVC)
- Standard C++ Library
- Windows/Linux/macOS compatible

## 🛠️ Build Instructions

### Using G++ (Recommended)
```bash
# Navigate to project directory
cd PLM_Simulation

# Compile the project
g++ -std=c++17 -O2 -Wall -Iinclude -o plm_sim src/*.cpp

# Run the application
./plm_sim        # Linux/macOS
.\plm_sim.exe    # Windows
```

### Using Make (if available)
```bash
make clean
make
./plm_sim
```

### Using VS Code
- Open the project in VS Code
- Press `Ctrl+Shift+P` → "Tasks: Run Build Task"
- Or use `Ctrl+Shift+B` (default build shortcut)

## 📁 Project Structure

```
PLM_Simulation/
├── include/           # Header files
│   ├── BOMItem.h
│   ├── BOMManager.h
│   ├── ChangeRequest.h
│   ├── Metadata.h
│   ├── PLMManager.h
│   ├── Product.h
│   └── Version.h
├── src/              # Source files
│   ├── main.cpp
│   ├── PLMManager.cpp
│   ├── Product.cpp
│   ├── ChangeRequest.cpp
│   ├── Version.cpp
│   ├── BOMItem.cpp
│   └── Metadata.cpp
├── .vscode/          # VS Code configuration
│   ├── c_cpp_properties.json
│   └── tasks.json
├── data/             # Auto-generated data files
│   ├── products.txt
│   └── changes.txt
├── Makefile
└── README.md
```

## 🎮 Usage

The application provides an interactive menu with the following options:

1. **Create Product** - Add new products with initial versions
2. **Add Version** - Create new versions for existing products
3. **List Products** - View all products in the system
4. **Show Product Details** - Display detailed product information and version history
5. **Raise Change Request** - Submit change requests for product modifications
6. **List Change Requests** - View all pending/approved/rejected change requests
7. **Approve Change Request** - Approve and apply change requests
8. **Reject Change Request** - Reject change requests with reasons
9. **Quit** - Exit the application

### Example Workflow

```bash
# Start the application
./plm_sim

# Create a new product
Choose: 1
Enter Product ID: PROD001
Enter Product name: Sample Widget
Author: John Doe
Initial description: Initial version of sample widget

# Add a change request
Choose: 5
Enter Product ID: PROD001
Target version: 1.1
Change description: add:SCREW001|M4 Screw|10
Requestor: Jane Smith

# Approve the change request
Choose: 7
Enter CR ID: 1
Approver name: John Doe
```

## 💾 Data Storage

The application automatically creates a `data/` directory and stores information in plain text files:

- **products.txt**: Product and version information
- **changes.txt**: Change request records

Data format is human-readable and uses pipe-separated values for easy debugging.

## 🔧 Advanced Features

### BOM Integration
When approving change requests, you can automatically add BOM items using the format:
```
add:PartId|Name|Quantity
```

Example: `add:BOLT001|M6 Bolt|5` will add 5 M6 bolts to the product's BOM.

## 🧪 Development

### VS Code Integration
The project includes VS Code configuration files for:
- IntelliSense support
- Build tasks
- C++17 standard compliance
- Include path resolution

### Compiler Warnings
Built with `-Wall` flag to catch potential issues during development.

## 📈 Future Enhancements

- [ ] JSON-based data storage
- [ ] SQLite database integration
- [ ] Web-based GUI interface
- [ ] REST API endpoints
- [ ] Multi-user support
- [ ] Advanced BOM analysis
- [ ] Export/Import functionality
- [ ] Unit test framework

## 🤝 Contributing

This is an academic project. Feel free to fork and enhance according to your needs.

## 📄 License

This project is created for educational purposes. Feel free to use and modify as needed.

## 👨‍💻 Author

Created as part of a C++ programming project demonstrating object-oriented design principles and file I/O operations.