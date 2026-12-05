#define STB_IMAGE_IMPLEMENTATION
#include "main.h"
#include "autons.hpp"
#include "buttons.hpp"
#include <filesystem>

#include <iostream>
#include <fstream>
#include <string>

void loadingScreenTask(){
    pros::delay(20);
    int time = 2000; // total time for loading screen in milliseconds
    std::string text = "1764P PARADOX";
    int timePerLetter = time / text.size();
    pros::screen::set_pen(0x151570); // navy blue background
    pros::screen::fill_rect(0, 0, 480, 240);
    
    pros::screen::set_eraser(0x151570);
    pros::screen::set_pen(0xffffff);
    for (size_t i = 0; i < text.size(); i++){
        pros::screen::print(pros::text_format_e_t::E_TEXT_LARGE, 120, 100, text.substr(0, i+1).c_str());
        pros::delay(timePerLetter);
    }

    pros::delay(20);
}
void cycleChasingRainbow(pros::adi::Led *leftStrip, pros::adi::Led *rightStrip) {
    // code to cycle through the rainbow colors on the led strip
    static float hue = 0.0f;
    hue += 1; // Increment hue to cycle through colors
    if (hue >= 360) hue -= 360; // Wrap hue around at 360

    for (int i = 0; i < leftStrip->length(); i++) {
        // Calculate color based on hue and position in the strip
        float t = (float)i / leftStrip->length();
        float r = 0, g = 0, b = 0;

        float c = 1 * 1;              // Chroma
        float x = c * (1 - std::fabs(fmod((hue + i * (180 / leftStrip->length())) / 60.0f, 2) - 1));
        float m = 1 - c;

        float currentHue = hue + i * (180 / leftStrip->length());
        if (currentHue >= 360) currentHue -= 360;

        if (currentHue >= 0 && currentHue < 60) {
            r = c; g = x; b = 0;
        }
        else if (currentHue >= 60 && currentHue < 120) {
            r = x; g = c; b = 0;
        }
        else if (currentHue >= 120 && currentHue < 180) {
            r = 0; g = c; b = x;
        }
        else if (currentHue >= 180 && currentHue < 240) {
            r = 0; g = x; b = c;
        }
        else if (currentHue >= 240 && currentHue < 300) {
            r = x; g = 0; b = c;
        }
        else { // 300 - 360
            r = c; g = 0; b = x;
        }

        // printf("Hue: %f\n", currentHue);
        leftStrip->set_pixel((int)(r * 255) << 16 | (int)(g * 255) << 8 | (int)(b * 255), i);
    }
    for (int i = 0; i < rightStrip->length(); i++) {
        // Calculate color based on hue and position in the strip
        float t = (float)i / rightStrip->length();
        float r = 0, g = 0, b = 0;

        float c = 1 * 1;              // Chroma
        float x = c * (1 - std::fabs(fmod((hue + i * (180 / rightStrip->length())) / 60.0f, 2) - 1));
        float m = 1 - c;

        float currentHue = 180 + hue + i * (180 / rightStrip->length());
        if (currentHue >= 360) currentHue -= 360;

        if (currentHue >= 0 && currentHue < 60) {
            r = c; g = x; b = 0;
        }
        else if (currentHue >= 60 && currentHue < 120) {
            r = x; g = c; b = 0;
        }
        else if (currentHue >= 120 && currentHue < 180) {
            r = 0; g = c; b = x;
        }
        else if (currentHue >= 180 && currentHue < 240) {
            r = 0; g = x; b = c;
        }
        else if (currentHue >= 240 && currentHue < 300) {
            r = x; g = 0; b = c;
        }
        else { // 300 - 360
            r = c; g = 0; b = x;
        }
        // printf("Hue: %f\n", currentHue);
        rightStrip->set_pixel((int)(r * 255) << 16 | (int)(g * 255) << 8 | (int)(b * 255), rightStrip->length() - 1 - i);
    }

}
void LightsTask(){
    float a;
    float b;
    while (true){
        switch (colorMode) {
            case 'S':
                // printf("solid mode\n");
                // solid mode, do nothing
                if (currentTeam == 'R') {
                    leftLEDStrip.set_all(0xFF0000); // set all leds to red
                    rightLEDStrip.set_all(0xFF0000); // set all leds to red
                } else if (currentTeam == 'B') {
                    leftLEDStrip.set_all(0x0000FF); // set all leds to blue
                    rightLEDStrip.set_all(0x0000FF); // set all leds to blue
                } else {
                    leftLEDStrip.set_all(0xFFFFFF); // set all leds to white
                    rightLEDStrip.set_all(0xFFFFFF); // set all leds to white
                }
                break;
            case 'R':
                // printf("rainbow mode\n");
            
                cycleChasingRainbow(&leftLEDStrip, &rightLEDStrip);

                break;
            case 'W':
                // printf("wave mode\n");
                // wave mode, set each led to a color based on a sine wave
                a = 0.25;
                b = 12;
                for (int i = 0; i < leftLEDStrip.length(); i++) {
                    float t = pros::millis() / 1000.0 + (float)i / leftLEDStrip.length();
                    unsigned int color = 0xff * (a * sinf(b*t) + (1 - a));
                    if (currentTeam == 'R') {
                        color = color << 16; // shift red to the correct position
                    } else if (currentTeam == 'B') {
                        color = color; // blue is already in the correct position
                    } else {
                        // if team is neither, do white
                        color = (color << 16) | (color << 8) | color; // set all colors to the same value for white
                    }
                    // color = color << 16;
                    leftLEDStrip[i] = color;
                    rightLEDStrip[i] = color;
                }
                break;
            case 'C': // clipper mode white and blue circling the robot
                // use a sine wave and make all negative values blue and all positive values white
                // printf("clipper mode\n");
                b = 12;
                for (int i = 0; i < leftLEDStrip.length(); i++) {
                    float t = pros::millis() / 1000.0 + (float)i / leftLEDStrip.length();
                    unsigned int color = (sinf(b*t));
                    if (color > 0) {
                        color = (127 * color) << 16 | (127 * color) << 8 | (127 * color); // white
                    } else {
                        color = -127 * color; // blue
                    }
                    leftLEDStrip[i] = color;
                    rightLEDStrip[i] = color;
                }
                break;
        }
        leftLEDStrip.update();
        pros::delay(50);
        rightLEDStrip.update();
        pros::delay(50);
    }
}
float minval(float a, float b){
    if (a < b) return a;
    return b;
}
int getWristTargetFromCascade(int cascadeHeight){
    float x1 = intakingHeight+50;
    float y1 = wristIntakingAngle;

    float x2 = minScoringHeight;
    float y2 = wristScoringAngle;
    // make it return the y of the line between these points between cascade height of x1 and x2
    float m = (y2 - y1) / (x2 - x1);
    float b = y1 - m * x1;

    if (cascadeHeight < x1+50) return y1;
    if (cascadeHeight > x2) return y2;

    return m * cascadeHeight + b;
}

lemlib::PID cascadePID(0.5, 0.0, 0.0,      0.0, false);
lemlib::PID wristPID(5, 0.0, 0.0,      0.0, false);

int droppedHeight = -1;
int raisingHeight = -1;
void motorTaskFunc(){
    while (true){
        if (dropping && droppingmacro){
            cascadeTarget = (cascade.get_position(0)+cascade.get_position(1))/2 - 300;
            if (cascadeTarget < 0){
                cascadeTarget = 0;
            }
            intaking = 7;
            runintake = true;
        } else if (droppingmacro) {
            if (droppedHeight == -1){
                droppedHeight = (cascade.get_position(0)+cascade.get_position(1))/2;
                raisingHeight = droppedHeight + 1500;
                if (raisingHeight > 5500){
                    raisingHeight = 5500;
                }
                cascadeTarget = raisingHeight;
                intaking = 4;
            } else if (abs(cascadeTarget - (cascade.get_position(0)+cascade.get_position(1))/2) < 100){
                intaking = 0;
                droppingmacro = false;
            }
        } else {
            droppedHeight = -1;
        }

        // int intaking = 0; // 0 = not intaking, 1 = intaking, 2 = toggling, 3 = scoring macro, 4 = outtaking, 5 = scoring ready, 6 = intake not spinning
        switch (intaking) {
            case 0://not intaking
                cascadeTarget = 0;
                intake.move(0);
                scoreMech.move(0);
                break;
            
            case 1://intake
                cascadeTarget = intakingHeight;
                intake.move(127);
                scoreMech.move(127);
                break;
        
            case 2: // = toggling, 
                cascadeTarget = 0;
                intake.move(-127);
                scoreMech.move(0);
                break;

            case 3: // scoring macro
                intake.move(127);
                scoreMech.move(-127);
                break;

            case 4://outtaking,
                intake.move(-127);
                scoreMech.move(-127);
                break;

            case 5://scoring ready
                if (runintake) {
                    scoreMech.move(127);
                }
                intake.move(0);
                break;
            case 6:// intake not spinning
                intake.move(0);
                scoreMech.move(0);
                break;
            case 7:
                if (runintake) {
                    scoreMech.move(127);
                }
                intake.move(0);
                break;
            case 8:
                cascadeTarget = intakingHeight;
                intake.move(-127);
                scoreMech.move(127);
                
                break;
            case 9://purge
                cascadeTarget = intakingHeight;
                intake.move(127);
                scoreMech.move(-127);
                break;
        }

        lastIntaking = intaking;
        
        int speed = cascadePID.update((cascadeTarget) - (cascade.get_position(0)+cascade.get_position(1))/2);
        if (speed > maxCascadeUp) speed = maxCascadeUp;
        if (speed < maxCascadeDown) speed = maxCascadeDown;
        cascade.move(speed);
        printf("cascade speed: %d, cascade target: %d, cascade position: %f\n", speed, cascadeTarget, (cascade.get_position(0)+cascade.get_position(1))/2);

        if (intaking == 0 || intaking == 3 || intaking == 9){
            speed = wristPID.update(0 - wrist.get_position()/11); // hold wrist up
            wrist.move(speed/2);
        } else if (intaking == 1) {// intaking while holding wrist horizontal
            speed = wristPID.update(getWristTargetFromCascade((cascade.get_position(0)+cascade.get_position(1))/2) - wrist.get_position()/11);
            wrist.move(speed);
        } else if (intaking == 5) {
            int target = minval(getWristTargetFromCascade((cascade.get_position(0)+cascade.get_position(1))/2), wrist.get_position()/11);
            speed = wristPID.update(target - wrist.get_position()/11);
            wrist.move(speed);
        } else if (intaking == 7) {
            speed = wristPID.update(wristScoringAngle - wrist.get_position()/11);
            wrist.move(speed);
        } else {
            wrist.brake();
        }

        pros::delay(20);
    }
}

void initialize() {
    pros::Task loadingScreen(loadingScreenTask);
	chassis.calibrate(true);
    wrist.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    cascade.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    pros::Task updateScreen(updateScreenTask);
    pros::Task lights(LightsTask);
    pros::Task motorTask(motorTaskFunc);


    pros::screen::touch_callback(getTouched, pros::E_TOUCH_PRESSED);
    pros::screen::touch_callback(getTouched, pros::E_TOUCH_HELD);
    pros::screen::touch_callback(getTouched, pros::E_TOUCH_RELEASED);


    wrist.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
}




/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {
    colorMode = 'C';
}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {
    colorMode = 'C';
}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
	runAuton();
}

void opcontrol() {
    while (true) {
        // Arcade control scheme
        int leftY = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

        // move the robot
        chassis.arcade(leftY, rightX, true, 0.6);
    
        if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
            intaking = 5;
            cascadeTarget = (cascade.get_position(0)+cascade.get_position(1))/2 + 300;
            if (cascadeTarget > 5500) {
                cascadeTarget = 5500;
            }
            runintake = true;
        } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
            intaking = 1;
        } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
            droppingmacro = true;
            dropping = true;
        } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_B)) { // Spins backwards only while held//
            intaking = 8;
        } else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_X)) {
            intaking = 0;
        } else if (intaking != 0 && !droppingmacro) { // Resets to 6 (stopped) as soon as UP is released
            intaking = 6;
        }

        if (master.get_digital_new_release(pros::E_CONTROLLER_DIGITAL_R2)){
            dropping = false;
        }
// if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT)) {
//              chassis.setPose(0,0,180);
                
                
//         toggleState = true;
//         toggle.set_value(toggleState);
//         pros::delay(100);
//         chassis.moveToPoint(0, 11, 2000, {.forwards=false, .maxSpeed=70, .minSpeed=60, .earlyExitRange=1}, false); // back off of toggle (if it over rotates the toggle then lower max and min speed each by 5 or ten)
//         toggleState = false;
//         toggle.set_value(toggleState);
//         chassis.turnToHeading(270, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
//         // stuff to make it put cascade all the way down while intaking
//         intaking = 7;
//         cascadeTarget = 0;
//         runintake = true;
//         chassis.moveToPoint(14, 11, 2000, {.forwards=false, .minSpeed=30, .earlyExitRange=2}, false); // back up to alliance goal//max speed was 50
//         ldrive.move(-40);
//         rdrive.move(-40);
        
//         intaking = 4; // outtake everything and drop the preload
//         pros::delay(100);

//         intaking = 3; // scoring macro, lifts up wrist while outtaking
//         pros::delay(100);//works at 200
//         intaking = 0;

//         resetOnGoal();

//         chassis.moveToPoint(-15, 0, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
//         chassis.turnToPoint(2, 22, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
//         driveToPin(2, 22, 2000);
//         chassis.turnToPoint(0, 0, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
//         intaking = 7;
//         cascadeTarget = 1200;
//         // chassis.swingToPoint(, 0, DriveSide::LEFT, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
//         driveToGoal(0, 0, 3000,70, 40);

//         droppingmacro = true;
//         dropping = true;
//         pros::delay(200);
//         dropping = false;
//         pros::delay(400);
        
//         resetOnGoal();

//         chassis.moveToPoint(0, 20, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
//         chassis.turnToPoint(19, 1, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
//         driveToPin(19, 1, 2000);
//         intaking = 7;
//         cascadeTarget = 2450;
//         runintake = true;
//         chassis.turnToPoint(0, 0, 1000, {.forwards=false}, false);
//         driveToGoal(-2, 4, 2000,70,40);

//         droppingmacro = true;
//         dropping = true;
//         pros::delay(200);
//         dropping = false;
//         pros::delay(400);
        
//         resetOnGoal();
//         }
      
        if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
            toggleState = true;
            toggle.set_value(toggleState);
        } else {
            toggleState = false;
            toggle.set_value(toggleState);
        }

        pros::delay(25);
    }
}