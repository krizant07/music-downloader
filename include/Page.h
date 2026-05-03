#ifndef PAGE
#define PAGE

#include <string>
#include "utils.h"
#include <notcurses/notcurses.h>

class Page {
#ifndef NDEBUG
    std::string m_debug { "DEBUG:\n"};
#endif
protected:
    ncplane* m_plane {};
    std::string m_name {};
    unsigned int m_dim_x {};
    unsigned int m_dim_y {};


public:
    Page(std::string_view name, ncplane* parent)
        : m_name { name }
        , m_dim_x { ncplane_dim_x(parent) }
        , m_dim_y { ncplane_dim_y(parent) } {
        ncplane_options opts { static_cast<int>(m_dim_y), static_cast<int>(m_dim_x), m_dim_y, m_dim_x, nullptr, nullptr, on_parent_resize, 0, 0, 0};
        m_plane = ncplane_create(parent, &opts);
    }

    void draw() {
        ncplane_erase(m_plane);
                
        ncplane_cursor_move_yx(m_plane, 0, 5);
        ncplane_printf(m_plane, "Hello, %s", m_name.c_str());
#ifndef NDEBUG
        size_t size;
        ncplane_cursor_move_yx(m_plane, m_dim_y - 15, 0);
        ncplane_puttext(m_plane, m_dim_y - 15, NCALIGN_LEFT, m_debug.c_str(), &size);
#endif
    }

    void show() {
        ncplane_move_yx(m_plane, 0, 0);
    }

    void hide() {
        ncplane_move_yx(m_plane, m_dim_y, m_dim_x);
    }

    void debug(std::string_view sv) {
#ifndef NDEBUG
        m_debug.append(sv);
#endif
    }
};

#endif
