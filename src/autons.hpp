#include "main.h"
#include "buttons.hpp"


void resetOnGoal(){
    chassis.setPose(sin(chassis.getPose().theta * M_PI/180) * 7.5,    cos(chassis.getPose().theta * M_PI/180) * 7.5,    chassis.getPose().theta);
}
void skipLastInches(float x, float y, float stopDistance){
    lemlib::Pose target = {x, y};
    float distance = chassis.getPose().distance(target);
    while (distance > stopDistance && (chassis.motionRunning)){
        distance = chassis.getPose().distance(target);
        pros::delay(25);
    }
    chassis.cancelMotion();
}

void driveToGoal(float x, float y, int timeout, float thefastmaxSpeed=127, float theslowmaxspeed=60){
    lemlib::Pose target = {x, y};
    float SlowDownRange = 14;
    float StopRange = 9;
    chassis.moveToPoint(x, y, timeout, {.forwards=false, .maxSpeed=thefastmaxSpeed, .minSpeed=theslowmaxspeed, .earlyExitRange=2}, true);
    skipLastInches(x, y, SlowDownRange);
    chassis.moveToPoint(x, y, timeout, {.forwards=false, .maxSpeed=theslowmaxspeed, .earlyExitRange=2}, true);
    skipLastInches(x, y, StopRange);
    ldrive.move(-30);
    rdrive.move(-30);
    pros::delay(100);
}
void driveToPin(float x, float y, int timeout, bool grabPin = true, bool vertical = true){
    lemlib::Pose target = {x, y};
    float SlowDownRange = 15;
    float StopRange = 8;
    if (vertical){
        intaking = 3;
        cascadeTarget = 800;
    } else {
        intaking = 7;
        cascadeTarget = 1000;
    }
    runintake = true;
    chassis.moveToPoint(x, y, timeout, {.forwards=false, .minSpeed=50}, true);
    float distance = chassis.getPose().distance(target);
    skipLastInches(x, y, SlowDownRange);
    chassis.moveToPoint(x, y, timeout, {.forwards=false, .maxSpeed=30}, true);
    distance = chassis.getPose().distance(target);
    skipLastInches(x, y, StopRange);
    chassis.turnToPoint(x, y, timeout, {.forwards=false}, true);
    if (grabPin){
        intaking = 7;
        cascadeTarget = 0;
        runintake = true;
    }
    chassis.waitUntilDone();
    if (!vertical){
        pros::delay(200);
    }
    pros::delay(200);
}

void trackAngle(){
    int i = 0;
    int max = graph.size();
    while (true){
        if (i == max){
            return;
        }
        graph[i] = chassis.getPose().theta;
        power[i] = ldrive.get_voltage();
        i++;
        pros::delay(20);
    }
}
void trackMovement(){
    int i = 0;
    int max = graph.size();
    while (true){
        if (i == max){
            return;
        }
        graph[i] = chassis.getPose().y;
        power[i] = ldrive.get_voltage();
        i++;
        pros::delay(20);
    }
}

// void resetAngle(float normalAngleOfWall){
//     float d1 = bldist.get()/25.4; // left sensor
//     float d2 = brdist.get()/25.4; // right sensor

//     float dDist = 7.5; // dist between distance sensors inches

//     float d1Out = d1 - d2;
//     float d2Out = 0;

//     float angle = atanf(d1Out/dDist)*180/M_PI + normalAngleOfWall;

//     chassis.setPose(chassis.getPose().x, chassis.getPose().y, angle);
// }
void setX(pros::Distance *sensor, float offset, int invert){
    chassis.setPose(invert * (sensor->get()/25.4 + offset), chassis.getPose().y, chassis.getPose().theta);
}
void setY(pros::Distance *sensor, float offset, int invert){
    chassis.setPose(chassis.getPose().x, invert * (sensor->get()/25.4 + offset), chassis.getPose().theta);
}



void skillsAuton(){
    switch(currentAuton){
    case 0:
        chassis.setPose(0,0,180);
                
                
        toggleState = true;
        toggle.set_value(toggleState);
        pros::delay(100);
        chassis.moveToPoint(0, 11, 2000, {.forwards=false, .maxSpeed=70, .minSpeed=60, .earlyExitRange=1}, false); // back off of toggle (if it over rotates the toggle then lower max and min speed each by 5 or ten)
        toggleState = false;
        toggle.set_value(toggleState);
        chassis.turnToHeading(270, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
        // stuff to make it put cascade all the way down while intaking
        intaking = 7;
        cascadeTarget = 0;
        runintake = true;
        chassis.moveToPoint(14, 11, 2000, {.forwards=false, .minSpeed=30, .earlyExitRange=2}, false); // back up to alliance goal//max speed was 50
        ldrive.move(-40);
        rdrive.move(-40);
        
        intaking = 4; // outtake everything and drop the preload
        pros::delay(100);

        intaking = 3; // scoring macro, lifts up wrist while outtaking
        pros::delay(100);//works at 200
        intaking = 0;

        resetOnGoal();

        chassis.moveToPoint(-15, 0, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
        chassis.turnToPoint(2, 22, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
        driveToPin(2, 22, 2000);
        chassis.turnToPoint(0, 0, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
        intaking = 7;
        cascadeTarget = 1200;
        // chassis.swingToPoint(, 0, DriveSide::LEFT, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
        driveToGoal(0, 0, 3000,70, 40);

        droppingmacro = true;
        dropping = true;
        pros::delay(200);
        dropping = false;
        pros::delay(400);
        
        resetOnGoal();

        chassis.moveToPoint(0, 20, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
        chassis.turnToPoint(19, 1, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
        driveToPin(19, 1, 2000);
        intaking = 7;
        cascadeTarget = 2450;
        runintake = true;
        chassis.turnToPoint(0, 0, 1000, {.forwards=false}, false);
        driveToGoal(-2, 4, 2000,70,40);

        droppingmacro = true;
        dropping = true;
        pros::delay(200);
        dropping = false;
        pros::delay(400);
        
        resetOnGoal();
        
        //STARTING MATCHLOADING

        // matchload 4th pin
        chassis.moveToPoint(36, 0, 3000, {}, false); // drive to x position of matchloader
        intaking = 1;
        chassis.turnToHeading(180, 3000, {}, false); // turn toward matchloader
        chassis.moveToPoint(38, -15, 3000, {}, false); // move into matchloader
        ldrive.move(40);
        rdrive.move(40);
        pros::delay(2000); // wait until pin has been matchloaded
        
        // stuff to raise cascade to height of 3600
        intaking = 7;
        cascadeTarget = 3750;
        runintake = true;
        
        chassis.moveToPoint(36, 0, 3000, {.forwards=false, .maxSpeed=60, .minSpeed=30, .earlyExitRange=2}, false); // back out of matchloader
        chassis.turnToPoint(0, 0, 3000, {.forwards=false, .minSpeed=30, .earlyExitRange=5}, false); // turn toward goal
        driveToGoal(1, 0, 4000, 60, 30); // first two numbers (0, 0) are the position of the goal. Third number is the timeout in milliseconds. 4th number is the speed to drive at

        // stuff to drop pin automatically
        droppingmacro = true;
        dropping = true;
        pros::delay(200);
        dropping = false;
        pros::delay(600);
        
        resetOnGoal();

        // matchload 5th pin
        chassis.moveToPoint(36, 0, 3000, {}, false);
        intaking = 1;
        chassis.turnToHeading(180, 3000, {}, false);
        chassis.moveToPoint(38, -15, 3000, {}, false);
        ldrive.move(40);
        rdrive.move(40);
        pros::delay(2000);
        intaking = 7;
        cascadeTarget = 4500;
        runintake = true;
        chassis.moveToPoint(36, 0, 3000, {.forwards=false, .maxSpeed=60, .minSpeed=30, .earlyExitRange=2}, false);
        chassis.turnToPoint(0, 0, 3000, {.forwards=false, .minSpeed=30, .earlyExitRange=5}, false);
        driveToGoal(1, 0, 4000, 40, 20);
        droppingmacro = true;
        dropping = true;
        pros::delay(200);
        dropping = false;
        pros::delay(600);
        resetOnGoal();

        // matchload 6th pin
        chassis.moveToPoint(36, 0, 3000, {}, false);
        intaking = 1;
        chassis.turnToHeading(180, 3000, {}, false);
        chassis.moveToPoint(38, -15, 3000, {}, false);
        ldrive.move(40);
        rdrive.move(40);
        pros::delay(2000);
        intaking = 7;
        cascadeTarget = 5500;
        runintake = true;
        chassis.moveToPoint(36, 0, 3000, {.forwards=false, .maxSpeed=60, .minSpeed=30, .earlyExitRange=2}, false);
        chassis.turnToPoint(0, 0, 3000, {.forwards=false, .minSpeed=30, .earlyExitRange=5}, false);
        driveToGoal(1, 0, 4000, 40, 20);
        droppingmacro = true;
        dropping = true;
        pros::delay(200);
        dropping = false;
        pros::delay(600);
        resetOnGoal();

        // matchload 1st pin
        chassis.moveToPoint(36, 0, 3000, {}, false);
        intaking = 1;
        chassis.turnToHeading(180, 3000, {}, false);
        chassis.moveToPoint(38, -15, 3000, {}, false);
        ldrive.move(40);
        rdrive.move(40);
        pros::delay(1500);

        intaking = 7;
        cascadeTarget = 0;
        runintake = true;

        chassis.moveToPoint(36, 0, 3000, {.forwards=false, .maxSpeed=60, .minSpeed=30, .earlyExitRange=2}, false);
        driveToGoal(29, 24, 4000, 70, 40);
        droppingmacro = true;
        dropping = true;
        pros::delay(200);
        dropping = false;
        pros::delay(400);


        resetOnGoal();

        // matchload 2nd pin
        chassis.moveToPoint(12, -24, 3000, {}, false);
        intaking = 1;
        chassis.turnToHeading(180, 3000, {}, false);
        chassis.moveToPoint(12, -35, 3000, {}, false);
        ldrive.move(40);
        rdrive.move(40);

       
        pros::delay(2500);
        intaking = 7;
        cascadeTarget = 1600; //change this 
        runintake = true;
        chassis.moveToPoint(12, -24, 3000, {.forwards=false, .maxSpeed=60, .minSpeed=30, .earlyExitRange=2}, false);
        driveToGoal(0, 0, 4000, 70, 40);
        droppingmacro = true;
        dropping = true;
        pros::delay(200);
        dropping = false;
        pros::delay(400);
        resetOnGoal();
        
        // // matchload 3rd pin
        // chassis.moveToPoint(12, -24, 3000, {}, false);
        // intaking = 1;
        // chassis.turnToHeading(180, 3000, {}, false);
        // chassis.moveToPoint(12, -35, 3000, {}, false);
        // ldrive.move(40);
        // rdrive.move(40);

       
        // pros::delay(2500);
        // intaking = 7;
        // cascadeTarget = 2450;//chaneg this 
        // runintake = true;
        // chassis.moveToPoint(12, -24, 3000, {.forwards=false, .maxSpeed=60, .minSpeed=30, .earlyExitRange=2}, false);
        // driveToGoal(0, 0, 5000, 70, 40);
        // droppingmacro = true;
        // dropping = true;
        // pros::delay(200);
        // dropping = false;
        // pros::delay(400);
        // resetOnGoal();

        chassis.moveToPoint(12, -10, 3000, {}, false);
        chassis.turnToHeading(180, 3000, {}, false);
        chassis.moveToPoint(10, 26.5, 3000, {.forwards=false}, false);
        chassis.turnToHeading(90, 3000, {}, false);
        chassis.moveToPoint(16, 26.5, 1500, {.minSpeed=100}, false);
       
        toggleState = true;
        toggle.set_value(toggleState);

        chassis.moveToPoint(-30,26.5, 3000, {.forwards=false, .maxSpeed=70, .minSpeed=60}, false);
        // // matchload 4th pin
        // chassis.moveToPoint(12, -24, 3000, {}, false);
        // intaking = 1;
        // chassis.turnToHeading(180, 3000, {}, false);
        // chassis.moveToPoint(12, -35, 3000, {}, false);
        // ldrive.move(40);
        // rdrive.move(40);

        // pros::delay(2000);
        // intaking = 7;
        // cascadeTarget = 3750; //change this 
        // runintake = true;
        // chassis.moveToPoint(12, -24, 3000, {.forwards=false, .maxSpeed=60, .minSpeed=30, .earlyExitRange=2}, false);
        // driveToGoal(0, 0, 5000, 70, 40);
        // droppingmacro = true;
        // dropping = true;
        // pros::delay(200);
        // dropping = false;
        // pros::delay(400);
        // resetOnGoal();


        break;
       
    case 1:// cascade height tuning

        chassis.setPose(0,0,180);
                
                
        toggleState = true;
        toggle.set_value(toggleState);
        pros::delay(100);
        chassis.moveToPoint(0, 11, 2000, {.forwards=false, .maxSpeed=70, .minSpeed=60, .earlyExitRange=1}, false); // back off of toggle (if it over rotates the toggle then lower max and min speed each by 5 or ten)
        toggleState = false;
        toggle.set_value(toggleState);
        chassis.turnToHeading(270, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
        // stuff to make it put cascade all the way down while intaking
        intaking = 7;
        cascadeTarget = 0;
        runintake = true;
        chassis.moveToPoint(14, 11, 2000, {.forwards=false, .minSpeed=30, .earlyExitRange=2}, false); // back up to alliance goal//max speed was 50
        ldrive.move(-40);
        rdrive.move(-40);
        
        intaking = 4; // outtake everything and drop the preload
        pros::delay(100);

        intaking = 3; // scoring macro, lifts up wrist while outtaking
        pros::delay(100);//works at 200
        intaking = 0;

        resetOnGoal();

        chassis.moveToPoint(-15, 0, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
        intaking = 7;
        cascadeTarget = 1000;
        runintake = true;
        chassis.turnToPoint(-2, 18, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
        chassis.moveToPoint(-2, 18, 2000, {.forwards=false, .minSpeed=10, .earlyExitRange=1}, false);
        chassis.turnToHeading(225, 1000, {}, true);
        pros::delay(100);
        intaking = 7;
        cascadeTarget = 0;
        chassis.waitUntilDone();
        pros::delay(200);
        intaking = 7;
        cascadeTarget = 1200;
        chassis.turnToPoint(0, 0, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
        // chassis.swingToPoint(, 0, DriveSide::LEFT, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
        driveToGoal(0, 0, 2000);

        droppingmacro = true;
        dropping = true;
        pros::delay(200);
        dropping = false;
        pros::delay(300);
        
        resetOnGoal();

        chassis.moveToPoint(0, 20, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
        chassis.turnToPoint(19, 1, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
        driveToPin(17, 1, 2000);
        intaking = 7;
        cascadeTarget = 2450;
        runintake = true;
        chassis.turnToPoint(0, 0, 1000, {.forwards=false}, false);
        driveToGoal(-2, 4, 2000);

        droppingmacro = true;
        dropping = true;
        pros::delay(200);
        dropping = false;
        pros::delay(400);
        
        resetOnGoal();
        
        //STARTING MATCHLOADING

        // matchload 4th pin
        chassis.moveToPoint(36, 0, 2000, {}, false); // drive to x position of matchloader
        intaking = 1;
        chassis.turnToHeading(180, 2000, {}, false); // turn toward matchloader
        chassis.moveToPoint(38, -14, 2000, {}, false); // move into matchloader
        pros::delay(2000); // wait until pin has been matchloaded
        
        // stuff to raise cascade to height of 3600
        intaking = 7;
        cascadeTarget = 3750;
        runintake = true;
        
        chassis.moveToPoint(36, 0, 2000, {.forwards=false, .maxSpeed=60, .minSpeed=30, .earlyExitRange=2}, false); // back out of matchloader
        chassis.turnToPoint(0, 0, 2000, {.forwards=false, .minSpeed=30, .earlyExitRange=5}, false); // turn toward goal
        driveToGoal(0, 0, 5000, 60); // first two numbers (0, 0) are the position of the goal. Third number is the timeout in milliseconds. 4th number is the speed to drive at

        // stuff to drop pin automatically
        droppingmacro = true;
        dropping = true;
        pros::delay(200);
        dropping = false;
        pros::delay(400);
        
        resetOnGoal();

        // matchload 5th pin
        chassis.moveToPoint(36, 0, 2000, {}, false);
        intaking = 1;
        chassis.turnToHeading(180, 2000, {}, false);
        chassis.moveToPoint(38, -14, 2000, {}, false);
        pros::delay(2000);
        intaking = 7;
        cascadeTarget = 4500;
        runintake = true;
        chassis.moveToPoint(36, 0, 2000, {.forwards=false, .maxSpeed=60, .minSpeed=30, .earlyExitRange=2}, false);
        chassis.turnToPoint(0, 0, 2000, {.forwards=false, .minSpeed=30, .earlyExitRange=5}, false);
        driveToGoal(0, 0, 5000, 60);
        droppingmacro = true;
        dropping = true;
        pros::delay(200);
        dropping = false;
        pros::delay(400);
        resetOnGoal();

        // matchload 6th pin
        chassis.moveToPoint(36, 0, 2000, {}, false);
        intaking = 1;
        chassis.turnToHeading(180, 2000, {}, false);
        chassis.moveToPoint(38, -14, 2000, {}, false);
        pros::delay(2000);
        intaking = 7;
        cascadeTarget = 5500;
        runintake = true;
        chassis.moveToPoint(36, 0, 2000, {.forwards=false, .maxSpeed=60, .minSpeed=30, .earlyExitRange=2}, false);
        chassis.turnToPoint(0, 0, 2000, {.forwards=false, .minSpeed=30, .earlyExitRange=5}, false);
        driveToGoal(0, 0, 5000, 60);
        droppingmacro = true;
        dropping = true;
        pros::delay(200);
        dropping = false;
        pros::delay(400);
        resetOnGoal();
        break;

    case 2://96 pt skills auto
        break;

    case 3: // end of skills parks and clears park
        break;

    case 4: // middle of skills clears park and scores whatever it picked up
        break;
    }
}





void runAuton(){
    if (currentSide == 'L'){
        switch (currentAuton){ // LEFT SIDE AUTONS
            case 0: // left 3-1 split
                chassis.setPose(0,0,180);
                
                
                toggleState = true;
                toggle.set_value(toggleState);
                pros::delay(100);
                chassis.moveToPoint(0, 11, 2000, {.forwards=false, .maxSpeed=70, .minSpeed=60, .earlyExitRange=1}, false); // back off of toggle (if it over rotates the toggle then lower max and min speed each by 5 or ten)
                toggleState = false;
                toggle.set_value(toggleState);
                chassis.turnToHeading(270, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                // stuff to make it put cascade all the way down while intaking
                intaking = 7;
                cascadeTarget = 0;
                runintake = true;
                chassis.moveToPoint(14, 11, 2000, {.forwards=false, .minSpeed=30, .earlyExitRange=2}, false); // back up to alliance goal//max speed was 50
                ldrive.move(-40);
                rdrive.move(-40);
                
                intaking = 4; // outtake everything and drop the preload
                pros::delay(100);

                intaking = 3; // scoring macro, lifts up wrist while outtaking
                pros::delay(100);//works at 200
                intaking = 0;

                resetOnGoal();

                chassis.moveToPoint(-15, 0, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
                intaking = 7;
                cascadeTarget = 1000;
                runintake = true;
                chassis.turnToPoint(-2, 18, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(-2, 18, 2000, {.forwards=false, .minSpeed=10, .earlyExitRange=1}, false);
                chassis.turnToHeading(225, 1000, {}, true);
                pros::delay(100);
                intaking = 7;
                cascadeTarget = 0;
                chassis.waitUntilDone();
                pros::delay(200);
                intaking = 7;
                cascadeTarget = 1200;
                chassis.turnToPoint(0, 0, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                // chassis.swingToPoint(, 0, DriveSide::LEFT, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                driveToGoal(0, 0, 2000);

                droppingmacro = true;
                dropping = true;
                pros::delay(200);
                dropping = false;
                pros::delay(300);
                
                resetOnGoal();

                chassis.moveToPoint(0, 20, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
                chassis.turnToPoint(19, 1, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                driveToPin(17, 1, 2000);
                intaking = 7;
                cascadeTarget = 2450;
                runintake = true;
                chassis.turnToPoint(0, 0, 1000, {.forwards=false}, false);
                driveToGoal(-2, 4, 2000);

                droppingmacro = true;
                dropping = true;
                pros::delay(200);
                dropping = false;
                pros::delay(400);
                resetOnGoal();

                chassis.moveToPoint(36, 0, 2000, {}, false);
                chassis.turnToHeading(180, 2000, {}, false);


                break;
            case 1:
                chassis.setPose(0,0,180);
                
                toggleState = true;
                toggle.set_value(toggleState);
                pros::delay(100);
                chassis.moveToPoint(0, 11, 2000, {.forwards=false, .maxSpeed=70, .minSpeed=60, .earlyExitRange=1}, false); // back off of toggle (if it over rotates the toggle then lower max and min speed each by 5 or ten)
                toggleState = false;
                toggle.set_value(toggleState);
                chassis.turnToHeading(270, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                // stuff to make it put cascade all the way down while intaking
                intaking = 7;
                cascadeTarget = 0;
                runintake = true;
                chassis.moveToPoint(14, 11, 2000, {.forwards=false, .minSpeed=30, .earlyExitRange=2}, false); // back up to alliance goal//max speed was 50
                ldrive.move(-40);
                rdrive.move(-40);
                
                intaking = 4; // outtake everything and drop the preload
                pros::delay(100);

                intaking = 3; // scoring macro, lifts up wrist while outtaking
                pros::delay(100);//works at 200
                intaking = 0;

                resetOnGoal();

                chassis.moveToPoint(-15, 0, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
                intaking = 7;
                cascadeTarget = 1000;
                runintake = true;
                chassis.turnToPoint(-2, 18, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(-2, 18, 2000, {.forwards=false, .minSpeed=10, .earlyExitRange=1}, false);
                chassis.turnToHeading(225, 1000, {}, true);
                pros::delay(100);
                intaking = 7;
                cascadeTarget = 0;
                chassis.waitUntilDone();
                pros::delay(200);
                intaking = 7;
                cascadeTarget = 1200;
                chassis.turnToPoint(0, 0, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                // chassis.swingToPoint(, 0, DriveSide::LEFT, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                driveToGoal(0, 0, 2000);

                droppingmacro = true;
                dropping = true;
                pros::delay(200);
                dropping = false;
                pros::delay(300);
                
                resetOnGoal();

                chassis.moveToPoint(0, 20, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
                chassis.turnToPoint(19, 1, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                driveToPin(17, 1, 2000);
                intaking = 7;
                cascadeTarget = 1700;
                runintake = true;
                chassis.moveToPoint(0, 20, 1000, {}, false);
                chassis.turnToPoint(-48, 0, 1000, {.forwards=false}, false);
                driveToGoal(-49, 5, 2000);

                droppingmacro = true;
                dropping = true;
                pros::delay(200);
                dropping = false;
                pros::delay(400);
                resetOnGoal();
                break;

            case 2:
                // AUTON 3 - 4 pin from ground
                chassis.setPose(0,0,180);

                toggleState = true;
                toggle.set_value(toggleState);
                pros::delay(100);
                chassis.moveToPoint(0, 10, 2000, {.forwards=false, .maxSpeed=60, .minSpeed=50}, false); // back off of toggle (if it over rotates the toggle then lower max and min speed each by 5 or ten)
                
                // stuff to make it put cascade all the way down while intaking
                intaking = 7;
                cascadeTarget = 0;
                runintake = true;
                toggleState = false;
                toggle.set_value(toggleState);

                chassis.turnToHeading(270, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(13.5, 10, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=1}, false); // back up to alliance goal//max speed was 50
                ldrive.move(-40);
                rdrive.move(-40);
                
                intaking = 4; // outtake everything and drop the preload
                pros::delay(100);
                
                intaking = 3; // scoring macro, lifts up wrist while outtaking
                pros::delay(100);//works at 200
                intaking = 0;
                resetOnGoal();
                
                chassis.moveToPoint(-15, 0, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
                skipLastInches(-15, 0, 2);
                intaking = 1;
                chassis.moveToPoint(-35, 21, 2000, {}, false);
                chassis.swingToHeading(300, DriveSide::LEFT, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(-25, 12, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=2}, false);
                chassis.turnToPoint(-24, 36, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(-24, 36, 2000, {.maxSpeed=60, .minSpeed=20, .earlyExitRange=5}, false);
                chassis.turnToHeading(30, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.turnToHeading(-30, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                intaking = 7;
                cascadeTarget=1500;
                runintake=true;
                driveToGoal(-4, 4, 2000);
                droppingmacro = true;
                dropping = true;
                pros::delay(200);
                dropping = false;
                pros::delay(400);
                resetOnGoal();
                break;

            case 3://this is nuetral then allaince
                chassis.setPose(0,0,180);//line up in middle
                toggleState = true;
                toggle.set_value(toggleState);
                pros::delay(100);
                chassis.moveToPoint(0, 12, 2000, {.forwards=false, .maxSpeed=80, .minSpeed=70}, false); // back off of toggle (if it over rotates the toggle then lower max and min speed each by 5 or ten)
                toggleState = false;
                toggle.set_value(toggleState);
                intaking = 1; // intaking into the robot
                chassis.turnToPoint(0, 35, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPose(8, 37, 55, 2000, {.minSpeed=10, .earlyExitRange=1}, false); // grab cup from standing//was y of 38
                chassis.turnToHeading(45, 1000, {.minSpeed=30, .earlyExitRange=5}, false);
                chassis.turnToHeading(65, 1000, {.minSpeed=30, .earlyExitRange=5}, false);
                chassis.turnToPoint(-18, 14, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=3}, false); // grab cup from standing
                pros::delay(500);
                // raise cascade and back up to score first cup + pin
                intaking = 5;
                cascadeTarget = 1700;
                runintake = true;
                
                chassis.moveToPoint(-19, 12, 2000, {.forwards=false, .minSpeed=10, .earlyExitRange=1}, false);
                droppingmacro = true;
                dropping = true;
                ldrive.move(-40);
                rdrive.move(-40);
                pros::delay(300);
                dropping = false;
                pros::delay(600);
                 cascadeTarget = 1700;

                intake.move(127);
                chassis.moveToPose(-2.7, 29.4,400,1000,{.minSpeed=100,}, false);
                intaking=1;
                chassis.turnToHeading(270,1000,{},false);
                chassis.moveToPose(-27,23,270,2000,{.maxSpeed=90},false);
                chassis.moveToPose(-18,15,300,1000,{.forwards=false},false);
                  intaking = 5;
                cascadeTarget = 800;
                runintake = true;//
            pros::delay (500);
                chassis.moveToPose(6.5,5.5,300,2000,{.forwards=false,.minSpeed=60,},false);
                pros::delay(500);
                intaking=5;
                droppingmacro = true;
                dropping = true;
                ldrive.move(-40);
                rdrive.move(-40);
                pros::delay(300);
                dropping = false;
                pros::delay(600);


                break;
            
            case 4://close side mid disrupt auton + 1-2 Split
                chassis.setPose(0,0,180);
                
                toggleState = true;
                toggle.set_value(toggleState);
                pros::delay(100);
                chassis.moveToPoint(0, 10, 2000, {.forwards=false, .maxSpeed=70, .minSpeed=60, .earlyExitRange=1}, false); // back off of toggle (if it over rotates the toggle then lower max and min speed each by 5 or ten)
                toggleState = false;
                toggle.set_value(toggleState);
                intaking = 7;
                cascadeTarget = 0;
                runintake = true;
                chassis.turnToHeading(270, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                // stuff to make it put cascade all the way down while intaking
                driveToGoal(14, 10, 2000);
                pros::delay(200);
                ldrive.move(-40);
                rdrive.move(-40);
                
                intaking = 4; // outtake everything and drop the preload
                pros::delay(100);

                intaking = 3; // scoring macro, lifts up wrist while outtaking
                pros::delay(100);//works at 200
                intaking = 0;

                resetOnGoal();

                chassis.moveToPoint(-15, 0, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
                chassis.turnToPoint(-24, 24, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                driveToPin(-19,23, 2000);
                intaking = 7;
                cascadeTarget = 2200;
                pros::delay(300);
                driveToGoal(-19, 47, 3000, 60);
                droppingmacro = true;
                dropping = true;
                ldrive.move(-40);
                rdrive.move(-40);
                pros::delay(200);
                dropping = false;
                pros::delay(400);

                resetOnGoal();

                chassis.moveToPoint(0, -30, 2000, {}, false);
                intaking = 1;
                chassis.turnToPoint(-14, -26, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(-15, -26, 2000, {}, false);

                chassis.moveToPoint(-5, -35, 2000, {.forwards=false}, false);
                chassis.turnToPoint(-22, -23, 2000, {.forwards=false}, false);
                driveToPin(-22, -23, 2000, true, false);
               
               
                break;
            
            default:
                break;
        }


    } else if (currentSide == 'R'){ // RIGHT SIDE AUTONS
        switch (currentAuton){
            case 0: // far side 4 pin (3 alliance 1 neutral)
                chassis.setPose(0,0,180);

                toggleState = true;
                toggle.set_value(toggleState);
                pros::delay(100);
                chassis.moveToPoint(0, 11, 2000, {.forwards=false, .maxSpeed=70, .minSpeed=60}, false); // back off of toggle (if it over rotates the toggle then lower max and min speed each by 5 or ten)
                
                // stuff to make it put cascade all the way down while intaking
                intaking = 7;
                cascadeTarget = 0;
                runintake = true;
                toggleState = false;
                toggle.set_value(toggleState);

                chassis.turnToHeading(90, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(-13, 16, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=1}, false); // back up to alliance goal//max speed was 50
                ldrive.move(-40);
                rdrive.move(-40);
                
                intaking = 4; // outtake everything and drop the preload
                pros::delay(100);
                
                intaking = 3; // scoring macro, lifts up wrist while outtaking
                pros::delay(100);//works at 200
                intaking = 0;
                resetOnGoal();

                chassis.moveToPoint(14, 0, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=1}, false);

                runintake = true;
                intaking = 7;
                cascadeTarget = 1000;

                chassis.turnToPoint(8, 14, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(8, 14, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=2}, false);
                chassis.moveToPoint(4, 19, 2000, {.forwards=false, .maxSpeed=70}, false);

                runintake = true;
                intaking = 7;
                cascadeTarget = 0;
                pros::delay(400);
                
                runintake = true;
                intaking = 7;
                cascadeTarget = 1500;
                pros::delay(200);

                chassis.turnToPoint(0, 7, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=4}, false);
                chassis.moveToPoint(0, 7, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=1}, false);

                droppingmacro = true;
                dropping = true;
                ldrive.move(-40);
                rdrive.move(-40);
                pros::delay(200);
                dropping = false;
                pros::delay(600);

                resetOnGoal();

                chassis.moveToPoint(0, 16, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
                chassis.turnToPoint(-15, 10, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                runintake = true;
                intaking = 7;
                cascadeTarget = 1000;
                chassis.moveToPoint(-15, 10, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(-19, 5, 2000, {.forwards=false}, false);

                runintake = true;
                intaking = 7;
                cascadeTarget = 0;
                pros::delay(400);
                
                runintake = true;
                intaking = 7;
                cascadeTarget = 2900;
                pros::delay(200);

                // go to goal with last pin held
                chassis.turnToPoint(-7, -3, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(-7, -3, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=2}, false);
                droppingmacro = true;
                dropping = true;
                ldrive.move(-40);
                rdrive.move(-40);
                pros::delay(400);
                dropping = false;
                pros::delay(600);
                

                break;
            case 1: // far side 4 2-2 split (2 alliance, 2 neutral)
                chassis.setPose(0,0,180);

                toggleState = true;
                toggle.set_value(toggleState);
                pros::delay(100);
                chassis.moveToPoint(0, 11, 2000, {.forwards=false, .maxSpeed=70, .minSpeed=60}, false); // back off of toggle (if it over rotates the toggle then lower max and min speed each by 5 or ten)
                
                // stuff to make it put cascade all the way down while intaking
                intaking = 7;
                cascadeTarget = 0;
                runintake = true;
                toggleState = false;
                toggle.set_value(toggleState);

                chassis.turnToHeading(90, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(-13, 16, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=1}, false); // back up to alliance goal//max speed was 50
                ldrive.move(-40);
                rdrive.move(-40);
                
                intaking = 4; // outtake everything and drop the preload
                pros::delay(100);
                
                intaking = 3; // scoring macro, lifts up wrist while outtaking
                pros::delay(100);//works at 200
                intaking = 0;
                resetOnGoal();

                chassis.moveToPoint(14, 0, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=1}, false);

                runintake = true;
                intaking = 7;
                cascadeTarget = 1000;

                chassis.turnToPoint(8, 14, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(8, 14, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=2}, false);
                chassis.moveToPoint(4, 19, 2000, {.forwards=false, .maxSpeed=70}, false);

                runintake = true;
                intaking = 7;
                cascadeTarget = 0;
                pros::delay(400);
                
                runintake = true;
                intaking = 7;
                cascadeTarget = 1500;
                pros::delay(200);

                chassis.turnToPoint(0, 7, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=4}, false);
                chassis.moveToPoint(0, 7, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=1}, false);

                droppingmacro = true;
                dropping = true;
                ldrive.move(-40);
                rdrive.move(-40);
                pros::delay(200);
                dropping = false;
                pros::delay(600);

                resetOnGoal();

                chassis.moveToPoint(0, 16, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
                chassis.turnToPoint(-15, 10, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                runintake = true;
                intaking = 7;
                cascadeTarget = 1000;
                chassis.moveToPoint(-15, 10, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(-19, 5, 2000, {.forwards=false}, false);

                runintake = true;
                intaking = 7;
                cascadeTarget = 0;
                pros::delay(400);
                
                runintake = true;
                intaking = 7;
                cascadeTarget = 2900;
                pros::delay(200);

                // go to goal with last pin held
                chassis.moveToPoint(5, 15, 2000, {}, false);
                chassis.turnToPoint(41, 1, 2000, {.forwards=false}, false);
                chassis.moveToPoint(41, 1, 2000, {.forwards=false}, false);
                droppingmacro = true;
                dropping = true;
                ldrive.move(-40);
                rdrive.move(-40);
                pros::delay(400);
                dropping = false;
                pros::delay(600);
                break;
            case 2: // 1 alliance 2 neutral
                chassis.setPose(0,0,180);

                toggleState = true;
                toggle.set_value(toggleState);
                pros::delay(100);
                chassis.moveToPoint(0, 11, 2000, {.forwards=false, .maxSpeed=70, .minSpeed=60}, false); // back off of toggle (if it over rotates the toggle then lower max and min speed each by 5 or ten)
                
                // stuff to make it put cascade all the way down while intaking
                intaking = 7;
                cascadeTarget = 0;
                runintake = true;
                toggleState = false;
                toggle.set_value(toggleState);

                chassis.turnToHeading(90, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(-13, 16, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=1}, false); // back up to alliance goal//max speed was 50
                ldrive.move(-40);
                rdrive.move(-40);
                
                intaking = 4; // outtake everything and drop the preload
                pros::delay(100);
                
                intaking = 3; // scoring macro, lifts up wrist while outtaking
                pros::delay(100);//works at 200
                intaking = 0;
                resetOnGoal();
                
                chassis.moveToPoint(38, 23, 3000, {}, true);
                chassis.waitUntil(2);
                intaking = 1;
                chassis.waitUntilDone();
                chassis.moveToPoint(12, 5, 3000, {.forwards=false}, false);
                chassis.turnToPoint(24, 24, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(24, 26, 2000, {.maxSpeed=90, .minSpeed=20, .earlyExitRange=3}, false);
                chassis.turnToHeading(0, 1000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.turnToHeading(30, 1000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.turnToHeading(0, 1000, {.minSpeed=20, .earlyExitRange=5}, false);
                
                // raise lift and back up to goal
                runintake = true;
                intaking = 7;
                cascadeTarget = 1600;

                chassis.turnToPoint(40, 4, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(40, 4, 2000, {.forwards=false, .maxSpeed=100, .minSpeed=20, .earlyExitRange=3}, false);
                droppingmacro = true;
                dropping = true;
                ldrive.move(-40);
                rdrive.move(-40);
                pros::delay(200);
                dropping = false;

                break;
            case 3: // 2-2 split intake
                   chassis.setPose(0,0,180);

                toggleState = true;
                toggle.set_value(toggleState);
                pros::delay(100);
                chassis.moveToPoint(0, 11, 2000, {.forwards=false, .maxSpeed=70, .minSpeed=60}, false); // back off of toggle (if it over rotates the toggle then lower max and min speed each by 5 or ten)
                
                // stuff to make it put cascade all the way down while intaking
                intaking = 7;
                cascadeTarget = 0;
                runintake = true;
                toggleState = false;
                toggle.set_value(toggleState);

                chassis.turnToHeading(90, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(-13, 16, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=1}, false); // back up to alliance goal//max speed was 50
                ldrive.move(-40);
                rdrive.move(-40);
                
                intaking = 4; // outtake everything and drop the preload
                pros::delay(100);
                
                intaking = 3; // scoring macro, lifts up wrist while outtaking
                pros::delay(100);//works at 200
                intaking = 0;
                resetOnGoal();

                chassis.moveToPoint(43, 12, 3000, {}, true);
                chassis.waitUntil(2);
                intaking = 1;
                chassis.waitUntilDone();
                chassis.swingToHeading(30, DriveSide::LEFT, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(30, 10, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=2}, false);
                skipLastInches(30, 10, 2);
                chassis.moveToPoint(24, 26, 2000, {.maxSpeed=80, .minSpeed=20, .earlyExitRange=3}, false);
                chassis.turnToHeading(0, 1000, {.minSpeed=20, .earlyExitRange=5}, false);
                driveToGoal(0, 0, 500, 80);
                intaking = 7;
                cascadeTarget = 1600;
                runintake = true;
                driveToGoal(0, 0, 4000, 80);
                droppingmacro = true;
                dropping = true;
                ldrive.move(-40);
                rdrive.move(-40);
                pros::delay(200);
                dropping = false;
                pros::delay(400);
                resetOnGoal();
                chassis.moveToPoint(40, 16, 2000, {}, false);
                chassis.swingToHeading(45, DriveSide::LEFT, 2000, {.minSpeed=20, .earlyExitRange=5}, false);
                chassis.moveToPoint(36, 12, 2000, {.minSpeed=20, .earlyExitRange=2}, false);
                chassis.turnToPoint(48, 24, 2000, {}, false);
                driveToPin(48, 24, 2000, true, false);
                break;
            case 4:
                chassis.setPose(0,0,0);
                break;
            default:
                break;
        }
 } else if (currentSide == 'S'){ // SKILLS AUTON
    skillsAuton();
    switch (currentAuton){
            case 0:
                chassis.setPose(0,0,0);

                break;

    case 1:
        chassis.setPose(0,0,90);
        break;
    
    case 2:
        chassis.setPose(0,0,0);
        break;
    
    }
        
    } else if (currentSide == 'T'){ // tune pid
        // pros::Task trackingAngleTask(trackAngle);
        // chassis.setPose(0,0,0);
        // chassis.turnToHeading(90, 100000, {}, false);
        // chassis.turnToHeading(180, 100000, {}, false);
        // chassis.turnToHeading(270, 100000, {}, false);
        // chassis.turnToHeading(0, 100000, {}, false);

        // pros::Task trackingMovementTask(trackMovement);
        // chassis.setPose(0,0,0);
        // chassis.moveToPoint(0, 36, 100000, {}, false);
        // chassis.moveToPoint(0, 0, 100000, {.forwards=false}, false);
        // chassis.moveToPoint(0, 36, 100000, {}, false);
        // chassis.moveToPoint(0, 0, 100000, {.forwards=false}, false);
    }
}
