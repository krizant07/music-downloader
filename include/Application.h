#ifndef APPLICATION
#define APPLICATION

#include <notcurses/notcurses.h>

#include "Search.h"

class Application {
    enum Mode {
        HOME,
        SEARCH,
    };
    notcurses* m_not_curses {};
    ncplane* m_std_plane {};
    ncinput m_nc_input {};
    timespec m_timespec {};
    bool m_running {};
    Mode m_mode {};

    std::unique_ptr<Page> m_home {};
    std::unique_ptr<Search> m_search {};
    
public:
    Application() 
    : m_running { true }
    , m_mode { Mode::HOME } {
        setlocale(LC_ALL, "UTF-8");


        notcurses_options opts {};
        opts.flags = NCOPTION_SUPPRESS_BANNERS;

        m_not_curses = notcurses_init(&opts, nullptr);
        if (m_not_curses == nullptr) {
        }

        m_std_plane = notcurses_stdplane(m_not_curses);
        if (m_std_plane == nullptr) {
        }
        
        m_home = std::make_unique<Page>("Home", m_std_plane);
        m_search = std::make_unique<Search>("Search", m_std_plane);

        m_home->show();
    }

    ~Application() {
        if(notcurses_stop(m_not_curses) != 0) {
        }
    };

    void run() {
        while(m_running) {
            set_timespec(m_timespec);
            handle_input();

            draw();

            notcurses_render(m_not_curses);
        }
    }
    
    void set_timespec(timespec &ts) {
        clock_gettime(CLOCK_MONOTONIC, &ts);
        ts.tv_nsec += 41'666'667; // ~24fps
        if (ts.tv_nsec >= 1'000'000'000) {
            ts.tv_nsec -= 1'000'000'000;
            ts.tv_sec += 1;
        }
    }
    
    void handle_input() {
        if  (notcurses_get(m_not_curses, &m_timespec, &m_nc_input) != 0) {
            if (m_nc_input.evtype == NCTYPE_PRESS || m_nc_input.evtype == NCTYPE_REPEAT) {
                if (m_nc_input.modifiers & NCKEY_MOD_CTRL) {
                    switch (m_nc_input.utf8[0]) {
                    case 'Q':
                        m_running = false;
                        break;
                    case '1':
                        hide_current_page();
                        m_home->show(); 
                        m_mode = Mode::HOME;
                        break;
                    case '2':
                        hide_current_page();
                        m_search->show(); 
                        m_mode = Mode::SEARCH;
                    }
                } else {
                    switch (m_mode) {
                    case Mode::HOME:
                        break;
                    case Mode::SEARCH:
                        m_search->input(m_nc_input);
                        break;
                    }
                }
            }
        }
    }

    void hide_current_page() {
        switch (m_mode) {
        case Mode::HOME:
            m_home->hide();
            break;
        case Mode::SEARCH:
            m_search->hide();
            break;
        }
    }

    void draw() {
        switch (m_mode) {
        case Mode::HOME:
            m_home->draw();
            break;
        case Mode::SEARCH:
            m_search->draw();
            break;
        }
    }   
};

#endif
