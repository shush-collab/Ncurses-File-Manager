# File Manager with TUI (Text User Interface)

A file management utility built using NCurses that enables users to perform file operations such as move, delete and copy directly in the terminal.

## Features
### 1. **File Operations via Keyboard Shortcuts**
   - **Move Files** (`M` key)  

   - **Copy Files** (`C` key)  

   - **Delete Files** (`D` key)  

   - **Rename Files** (`R` key) 

## Dependencies

- GCC
- Make
- Docker
- Ncurses (for terminal UI)
- Standard C libraries (libc, POSIX headers)
- Check
  
## Build Instructions

1. Clone the repository:
```bash
git clone https://github.com/programming-fundamentals-class/transfer-test-shush-collab.git
cd transfer-test-shush-collab
```
2. Docker Build
```bash
sudo docker build -t filemanager-tui .
sudo docker run --rm -it filemanager-tui
```

3. Build the project:
```bash
make
```

4. Run tests:
```bash
make test
```

## Usage Examples

```bash
./build/file_manager
```
