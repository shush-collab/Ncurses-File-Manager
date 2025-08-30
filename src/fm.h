#ifndef FILEMGR_H
#define FILEMGR_H

#include <time.h>
#include <sys/types.h>
#include <ncurses.h>

#define MAX_ENTRIES 4096
#define MAX_PATH 1024

typedef struct{
    char *name;
    off_t size;
    time_t mod_time;
    int is_dir;
} FileEntry;

extern FileEntry files[MAX_ENTRIES];
extern int sizeOfDir;
extern int selected;

int confirm_delete(const char *name);
void draw_menu(WINDOW *win, FileEntry entries[], int count, int selected, int start_row);
void prompt_input(const char *label, char *buf, size_t bufsz);
int is_directory(const char *path);
int load_dir(const char *path);
void free_entries(void);
int copy_file(const char *src, const char *dst);
int move_file(const char *src, const char *dst);
int delete_file(const char *path);

#endif
