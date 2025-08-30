#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include "fm.h"

#define STATUS_ROW 0
#define LIST_START 2

int main() {
    int ch;
    char cwd[MAX_PATH], dst[MAX_PATH];

    initscr();
    start_color();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    init_pair(1, COLOR_GREEN, COLOR_BLACK); 
    init_pair(2, COLOR_RED, COLOR_BLACK);  

    getcwd(cwd, sizeof(cwd));
    if (load_dir(cwd) < 0) {
        endwin();
        perror("opendir");
        return EXIT_FAILURE;
    }

    while (1) {
        clear();
        getcwd(cwd, sizeof(cwd));
        mvprintw(0, 0, "Directory: %s    (Enter=cd  c=copy  m=move  r=rename  d=del  q=quit)", cwd);

        draw_menu(stdscr, files, sizeOfDir, selected, 2);
        refresh();

        ch = getch();
        switch (ch) {
            case KEY_UP:
                if (selected > 0) selected--;
                break;
            case KEY_DOWN:
                if (selected < sizeOfDir-1) selected++;
                break;

            case '\n': case KEY_ENTER: {
                const char *name = files[selected].name;
                if (strcmp(name, "..")==0) chdir("..");
                else if (files[selected].is_dir) chdir(name);
                free_entries();
                selected = 0;
                getcwd(cwd, sizeof(cwd));
                load_dir(cwd);
                break;
            }

            case 'c': case 'C': {
                const char *src = files[selected].name;
                prompt_input("Copy to-> ", dst, sizeof(dst));
                if (copy_file(src, dst)==0) mvprintw(LINES-2, 0, "Copied %s -> %s", src, dst);
                else mvprintw(LINES-2, 0, "Copy failed: %s", strerror(errno));
                getch();
                break;
            }

            case 'm': case 'M': {
                const char *src = files[selected].name;
                prompt_input("Move to: ", dst, sizeof(dst));
                if (move_file(src, dst)==0) mvprintw(LINES-2, 0, "Moved %s -> %s", src, dst);
                else mvprintw(LINES-2, 0, "Move failed: %s", strerror(errno));
                getch();

                free_entries();
                selected = 0;
                getcwd(cwd, sizeof(cwd));
                load_dir(cwd);
                break;
            }

            case 'r': case 'R': {
                const char *old = files[selected].name;
                prompt_input("Rename to-> ", dst, sizeof(dst));
                if (rename(old, dst)==0) mvprintw(LINES-2, 0, "Renamed %s -> %s", old, dst);
                else mvprintw(LINES-2, 0, "Rename failed-> %s", strerror(errno));
                getch();
                free_entries();
                selected = 0;
                getcwd(cwd, sizeof(cwd));
                load_dir(cwd);
                break;
            }

            case 'd': case 'D': {
                const char *tgt = files[selected].name;
                if (strcmp(tgt, "..")!=0 && confirm_delete(tgt)) {
                    if (delete_file(tgt)==0) mvprintw(LINES-2, 0, "Deleted %s", tgt);
                    else mvprintw(LINES-2, 0, "Delete failed: %s", strerror(errno));
                    getch();
                    free_entries();
                    selected = 0;
                    getcwd(cwd, sizeof(cwd));
                    load_dir(cwd);
                }
                break;
            }

            case 'q': case 'Q':
                free_entries();
                endwin();
                return EXIT_SUCCESS;
        }
    }
}
