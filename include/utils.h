#ifndef UTILS
#define UTILS

#include <string>
#include <notcurses/notcurses.h>

void music_brainz_test();
void log(std::string_view sv);
void draw_vline(ncplane* plane, unsigned int y, unsigned int x, unsigned int length);
int on_parent_resize(struct ncplane* child);

#endif
