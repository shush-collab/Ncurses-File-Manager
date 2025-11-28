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

1. Clone the repository and change into it.
2. Install build dependencies (Debian/Ubuntu example):
   ```bash
   sudo apt-get update
   sudo apt-get install -y build-essential libncurses-dev check libsubunit-dev pkg-config
   ```
3. Build the project:
   ```bash
   make
   ```
4. Run tests:
   ```bash
   make test
   ```

## Docker

If you hit `permission denied` talking to the Docker daemon, prefix the commands with `sudo` (shown below) or add your user to the `docker` group and re-login.

```bash
sudo docker build -t filemanager-tui .
sudo docker run --rm -it filemanager-tui
```

## Usage Examples

```bash
./build/file_manager
```
