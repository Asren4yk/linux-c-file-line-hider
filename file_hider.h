#ifndef FILE_HIDER_H
#define FILE_HIDER_H

int hide_line(const char *filename, int target_line);
int restore_line(const char *filename, int target_line);

#endif
