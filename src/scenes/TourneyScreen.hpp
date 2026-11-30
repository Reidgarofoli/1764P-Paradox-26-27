#include "../drawing.hpp"


extern Scene TourneyScreenScene;
extern Scene HomeScreenScene;

struct Auton {
    std::string name;
    asset file;
};
/*
"3-1 split",
"1-2 split intake",
"2-2 split intake",
"nuetral then allaince",
"neu+ally no mid"
*/

ASSET(closethreeonesplit_png);
ASSET(closeonetwosplitintake_png);
ASSET(closetwotwosplitintake_png);
ASSET(farthreeonesplit_png);
ASSET(fartwotwosplit_png);
ASSET(onetwosplitnomid_png);


std::vector<Auton> Autons = {
    {"Close: 3-1 split", closethreeonesplit_png},
    {"Close: 1-2 split intake", closeonetwosplitintake_png},
    {"Close: 2-2 split intake", closetwotwosplitintake_png},
    {"Close: idk 1", closetwotwosplitintake_png},
    {"Close: idk 2", closetwotwosplitintake_png},
    {"Far: 3-1 split", farthreeonesplit_png},
    {"Far: 2-2 split", fartwotwosplit_png},
    {"Far: 1-2 split no mid", onetwosplitnomid_png}
};


int autonCatalogueIndex = 0;

inline void drawTourneyScreen(){
    pros::screen::set_pen(0x151570); // navy blue background
    pros::screen::fill_rect(0, 0, 480, 240);

    // drawImage("./assets/homeIcon.png", 5, 5, 50, 50);
    drawAsset(homeIcon_png, 5, 5, 50, 50);

    pros::screen::print(pros::text_format_e_t::E_TEXT_LARGE, 100, 17, "%s", Autons[autonCatalogueIndex].name.c_str());
    // drawImage(Autons[autonCatalogueIndex].file, 5, 60, 470, 175);
    drawAsset(Autons[autonCatalogueIndex].file, 5, 60, 470, 175); 
}

inline void touchFunctionTourneyScreen(pros::screen_touch_status_s_t status){
    if (status.touch_status == pros::last_touch_e_t::E_TOUCH_PRESSED){
        if (getPressed(status, 5, 5, 50, 50)){
            currentScene = HomeScreenScene;
        }
        if (getPressed(status, 0, 60, 100, 180)){
            autonCatalogueIndex--;
            if (autonCatalogueIndex < 0) autonCatalogueIndex = 0;
        }
        if (getPressed(status, 380, 60, 100, 180)){
            autonCatalogueIndex++;
            if (autonCatalogueIndex > (Autons.size()-1)) autonCatalogueIndex = Autons.size()-1;
        }
    }
}
