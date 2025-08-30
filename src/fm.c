#include "fm.h"
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>
#include <stdio.h>
#include <inttypes.h>

FileEntry files[MAX_ENTRIES];
int sizeOfDir = 0;
int selected = 0;

int is_directory(const char *path){
    struct stat st;
    return (stat(path, &st) == 0 && S_ISDIR(st.st_mode));
}

int load_dir(const char *path){
    DIR *dp = opendir(path);
    struct dirent *de;
    struct stat st;
    char fullpath[MAX_PATH];

    sizeOfDir = 0;
    if (!dp) return -1;

    files[sizeOfDir++] = (FileEntry){.name = strdup(".."), .size = 0, .mod_time = time(NULL), .is_dir = 1};
    while ((de = readdir(dp)) && sizeOfDir < MAX_ENTRIES){
        if (de->d_name[0] == '.') continue;
        snprintf(fullpath, MAX_PATH, "%s/%s", path, de->d_name);
        if (stat(fullpath, &st) < 0) continue;
        files[sizeOfDir++] = (FileEntry){.name = strdup(de->d_name), .size = st.st_size, .mod_time = st.st_mtime, .is_dir = S_ISDIR(st.st_mode)};
    }
    closedir(dp);
    return 0;
}

void free_entries(void){
    for (int i = 0; i < sizeOfDir; i++) free(files[i].name);
    
}

void prompt_input(const char *label, char *buf, size_t bufsz){
    echo();
    mvprintw(LINES - 1, 0, "%s", label);
    getnstr(buf, bufsz - 1);
    noecho();
    move(LINES - 1, 0);
    clrtoeol();
}

int copy_file(const char *src, const char *dst){
    int in_fd = open(src, O_RDONLY);
    if (in_fd < 0) return -1;
    int out_fd = open(dst, O_WRONLY | O_CREAT | O_TRUNC,S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (out_fd < 0){
        close(in_fd);
        return -1;
    }
    char buf[4096];
    ssize_t n;
    while ((n = read(in_fd, buf, sizeof(buf))) > 0){
        if (write(out_fd, buf, n) != n){
            close(in_fd);
            close(out_fd);
            return -1;
        }
    }
    close(in_fd);
    close(out_fd);
    return (n < 0) ? -1 : 0;
}

int move_file(const char *src, const char *dst){
    return rename(src, dst);
}

int delete_file(const char *path){
    return remove(path);
}

void draw_menu(WINDOW *win, FileEntry entries[], int count, int selected, int start_row){
    wattron(win, A_BOLD);
    mvwprintw(win, start_row - 1, 2, "%-30s %10s   %19s", "Name", "Size", "Modified");
    wattroff(win, A_BOLD);

    for (int i = 0; i < count; i++){
        if (i == selected) wattron(win, A_REVERSE);

        if (entries[i].is_dir) wattron(win, COLOR_PAIR(1));
        else wattron(win, COLOR_PAIR(2));

        char timebuf[20];
        struct tm *tm_info = localtime(&entries[i].mod_time);
        strftime(timebuf, sizeof(timebuf), "%F %T", tm_info);

        mvwprintw(win, start_row + i, 2, "%-30s %10" PRIdMAX "   %s", entries[i].name, (intmax_t)entries[i].size, timebuf);

        if (entries[i].is_dir) wattroff(win, COLOR_PAIR(1));
        else wattroff(win, COLOR_PAIR(2));
        if (i == selected) wattroff(win, A_REVERSE);
    }
}

int confirm_delete(const char *name){
    int ch;
    echo();
    mvprintw(LINES - 2, 0, "Delete '%s'? (y/n): ", name);
    noecho();
    ch = getch();
    move(LINES - 2, 0);
    clrtoeol();
    return (ch == 'y' || ch == 'Y');
}
