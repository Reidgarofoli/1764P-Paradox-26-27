#pragma once
#include "../../drawing.hpp"


extern Scene TempsScreenScene;

extern Scene AutonScreenScene;
extern Scene DebugScreenScene;
extern Scene HomeScreenScene;

void setTextColorByTemp(float temp){
    if (temp <= 30){
        pros::screen::set_pen(0x66ff00); // good temp
    } else if (temp <= 40){
        pros::screen::set_pen(0xffff00); // mid temp
    } else {
        pros::screen::set_pen(0xff0000); // hot temp
    }
}

inline void drawTempsScreen(){
    pros::screen::set_pen(0x151570); // navy blue background
    pros::screen::fill_rect(0, 0, 480, 240);

    // title categories
    //outline buttons
    pros::screen::set_pen(0x323232);
    pros::screen::draw_rect(63, 7, 193, 52);
    pros::screen::fill_rect(200, 7, 335, 52);
    pros::screen::draw_rect(342, 7, 472, 52);

    pros::screen::set_eraser(0x151570);
    pros::screen::set_pen(0xffffff);
    pros::screen::print(pros::text_format_e_t::E_TEXT_LARGE, 75, 17, "AUTON");
    pros::screen::print(pros::text_format_e_t::E_TEXT_LARGE, 355, 17, "DEBUG");
    pros::screen::set_eraser(0x323232);
    pros::screen::print(pros::text_format_e_t::E_TEXT_LARGE, 210, 17, "TEMPS");
    
    drawAsset(homeIcon_png, 5, 5, 50, 50);


    pros::screen::set_pen(0xffffff);
    pros::screen::set_eraser(0x151570);

    for (int i = 0; i < ldrive.get_temperature_all().size(); i++){
        setTextColorByTemp(ldrive.get_temperature(i));
        pros::screen::print(pros::text_format_e_t::E_TEXT_SMALL, 20, 80 + i*10, "ldrive[%d]: %f", i, ldrive.get_temperature(i));
    }
    
    for (int i = 0; i < rdrive.get_temperature_all().size(); i++){
        setTextColorByTemp(rdrive.get_temperature(i));
        pros::screen::print(pros::text_format_e_t::E_TEXT_SMALL, 20, 110 + i*10, "rdrive[%d]: %f", i, rdrive.get_temperature(i));
    }
   

    setTextColorByTemp(cascade.get_temperature(0));
    pros::screen::print(pros::text_format_e_t::E_TEXT_SMALL, 20, 140 + 0*11, "winch 1: %f", cascade.get_temperature(0));
    pros::screen::print(pros::text_format_e_t::E_TEXT_SMALL, 20, 140 + 1*11, "winch 2: %f", cascade.get_temperature(1));
    setTextColorByTemp(intake.get_temperature());
    pros::screen::print(pros::text_format_e_t::E_TEXT_SMALL, 20, 150 + 2*11, "intake: %f", intake.get_temperature());
    setTextColorByTemp(scoreMech.get_temperature());
    pros::screen::print(pros::text_format_e_t::E_TEXT_SMALL, 20, 150 + 3*11, "score mech: %f", scoreMech.get_temperature());
    setTextColorByTemp(wrist.get_temperature());
    pros::screen::print(pros::text_format_e_t::E_TEXT_SMALL, 20, 150 + 4*11, "wrist: %f", wrist.get_temperature());

    
    pros::screen::set_pen(0xffffff);
    pros::screen::print(pros::text_format_e_t::E_TEXT_SMALL, 20, 220, "battery: %d", 30);


    updateScreen = true;
}

inline void touchFunctionTempsScreen(pros::screen_touch_status_s_t status){
    // check if home button is pressed
    if (status.touch_status == pros::last_touch_e_t::E_TOUCH_PRESSED){
        if (getPressed(status, 5, 5, 50, 50)){
            currentScene = HomeScreenScene;
        }
        if (getPressed(status, 63, 7, 130, 45)){
            currentScene = AutonScreenScene;
        }
        if (getPressed(status, 200, 7, 135, 45)){
            currentScene = TempsScreenScene;
        }
        if (getPressed(status, 342, 7, 130, 45)){
            currentScene = DebugScreenScene;
        }
    }
}