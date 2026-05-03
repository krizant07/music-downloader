#include <iostream>
#include <fstream>

#include <musicbrainz5/ArtistList.h>
#include <musicbrainz5/Metadata.h>
#include <musicbrainz5/Artist.h>
#include <musicbrainz5/Query.h>

#include <notcurses/notcurses.h>

void log(std::string_view sv) {
    std::fstream file {};
    file.open("/tmp/md_debug_log", std::ios::app);
    file << sv << std::endl;
    flush(file);
}


void music_brainz_test() {
    MusicBrainz5::CQuery query("krizant2007@gmail.com");
    MusicBrainz5::CMetadata metadata {};
    MusicBrainz5::CArtistList* artists {};
    MusicBrainz5::CArtist* artist {};
    MusicBrainz5::CQuery::tParamMap params {};
    int num {};
    params["query"] = "eminem";
    metadata = query.Query("artist", "", "", params);
    artists = metadata.ArtistList();
    if (artists) {
        std::cout << "Artist list does exist\n";
        num = artists->NumItems();
    }

    for(int i = 0; i < num; ++i) {
        artist = artists->Item(i);
        if (artist) {
            std::cout << "---" << std::endl;
            std::cout << "Name:      " << artist->Name() << std::endl;
            std::cout << "ID:        " << artist->ID() << std::endl;
            std::cout << "SortName:  " << artist->SortName() << std::endl;
            std::cout << "Type:      " << artist->Type() << std::endl;
            std::cout << "---" << std::endl;
        }
    }
}


void draw_vline(ncplane* plane, unsigned int y, unsigned int x, unsigned int length) {
    if (length < 2) length = 2;
    nccell t = NCCELL_TRIVIAL_INITIALIZER;
    nccell m = NCCELL_TRIVIAL_INITIALIZER;
    nccell b = NCCELL_TRIVIAL_INITIALIZER;
    nccell_load(plane, &t, "┬");
    nccell_load(plane, &m, "│");
    nccell_load(plane, &b, "┴");

    ncplane_putc_yx(plane, y, x, &t);

    ncplane_cursor_move_yx(plane, y+1, x);
    ncplane_vline(plane, &m, length-2);

    ncplane_putc_yx(plane, y+length-1, x, &b);

    nccell_release(plane, &t);
    nccell_release(plane, &m);
    nccell_release(plane, &b);

}

int on_parent_resize(struct ncplane* child) {
    struct ncplane* parent = ncplane_parent(child);
    if (!parent) return 0;

    unsigned parent_rows, parent_cols;
    ncplane_dim_yx(parent, &parent_rows, &parent_cols);

    // Resize the child to match the parent's new dimensions
    // Note: ncplane_resize requires keep parameters; 
    // using 0,0,0,0 keeps nothing, effectively replacing the plane
    if (ncplane_resize(child, 0, 0, 0, 0, 0, 0, parent_rows, parent_cols) != 0) {
        return -1;
    }
    return 0;
}

