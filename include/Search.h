#ifndef SEARCH_CLASS
#define SEARCH_CLASS

#include "Page.h"
#include "utils.h"
#include <format>
#include <memory>


class SearchBar {
    ncplane* m_plane {};
    unsigned int m_y {};
    unsigned int m_x {};
    unsigned int m_w {};
    std::string m_input {};

public:

    SearchBar(ncplane* parent, unsigned int y, unsigned int x, unsigned int w)
    : m_y { y }
    , m_x { x }
    , m_w { w } { 
        ncplane_options opts { static_cast<int>(m_y), static_cast<int>(m_x), 3, m_w, nullptr, nullptr, on_parent_resize, 0, 0, 0 };
        m_plane = ncplane_create(parent, &opts);
    }

    void draw() {
        ncplane_erase(m_plane);

        ncplane_cursor_move_yx(m_plane, 0, 0);
        ncplane_rounded_box_sized(m_plane, 0, 0, 3, m_w, 0);

        ncplane_cursor_move_yx(m_plane, 1, 1);
        ncplane_printf(m_plane, "Query: %s", m_input.c_str());

        draw_vline(m_plane, 0, m_w - 10, 3); 
    }

    void input(const char input[]) {
        m_input.append(input);
    }

    std::string_view content() const {
        return m_input;
    }

    void clear() {
        m_input.clear();
    }
    
};

class Search: public Page {
    std::unique_ptr<SearchBar> m_bar {};

public:
    Search(std::string_view name, ncplane* parent)
    : Page(name, parent) 
    , m_bar { std::make_unique<SearchBar>(m_plane, 1, m_dim_x * 0.05, m_dim_x * 0.9) } {}

    void draw() {
        Page::draw();

        m_bar->draw();
    }

    void input(const ncinput& ni) {
        if (ni.eff_text[0] == NCKEY_ENTER) {
            submit_query();
        } else {
            m_bar->input(ni.utf8);
        }
    }

    void submit_query() {
        debug(std::format("QUERY SUBMITTED: {}\n", m_bar->content()));
        m_bar->clear();
    }
};

#endif
