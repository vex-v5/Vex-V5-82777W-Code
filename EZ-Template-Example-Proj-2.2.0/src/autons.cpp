#include "main.h"

/////
// For instalattion, upgrading, documentations and tutorials, check out website!
// https://ez-robotics.github.io/EZ-Template/
/////


const int DRIVE_SPEED = 100; // This is 110/127 (around 87% of max speed).  We don't suggest making this 127.
                             // If this is 127 and the robot tries to heading correct, it's only correcting by
                             // making one side slower.  When this is 87%, it's correcting by making one side
                             // faster and one side slower, giving better heading correction.
const int TURN_SPEED  = 60;
const int SWING_SPEED = 90;



///
// Constants
///

// It's best practice to tune constants when the robot is empty and with heavier game objects, or with lifts up vs down.
// If the objects are light or the cog doesn't change much, then there isn't a concern here.

void default_constants() {
  chassis.set_slew_min_power(80, 80);
  chassis.set_slew_distance(7, 7);
  chassis.set_pid_constants(&chassis.headingPID, 11, 0, 20, 0);
  chassis.set_pid_constants(&chassis.forward_drivePID, 0.45, 0, 5, 0);
  chassis.set_pid_constants(&chassis.backward_drivePID, 0.45, 0, 5, 0);
  chassis.set_pid_constants(&chassis.turnPID, 5, 0.001, 41.5, 13);
  chassis.set_pid_constants(&chassis.swingPID, 7, 0, 45, 0);
}

void one_mogo_constants() {
  chassis.set_slew_min_power(80, 80);
  chassis.set_slew_distance(7, 7);
  chassis.set_pid_constants(&chassis.headingPID, 11, 0, 20, 0);
  chassis.set_pid_constants(&chassis.forward_drivePID, 0.5, 0, 5, 0);
  chassis.set_pid_constants(&chassis.backward_drivePID, 0.45, 0, 5, 0);
  chassis.set_pid_constants(&chassis.turnPID, 5, 0.003, 35, 15);
  chassis.set_pid_constants(&chassis.swingPID, 7, 0, 45, 0);
}

void two_mogo_constants() {
  chassis.set_slew_min_power(80, 80);
  chassis.set_slew_distance(7, 7);
  chassis.set_pid_constants(&chassis.headingPID, 11, 0, 20, 0);
  chassis.set_pid_constants(&chassis.forward_drivePID, 0.45, 0, 5, 0);
  chassis.set_pid_constants(&chassis.backward_drivePID, 0.45, 0, 5, 0);
  chassis.set_pid_constants(&chassis.turnPID, 5, 0.003, 35, 15);
  chassis.set_pid_constants(&chassis.swingPID, 7, 0, 45, 0);
}


void modified_exit_condition() {
  chassis.set_exit_condition(chassis.turn_exit, 100, 3, 500, 7, 500, 500);
  chassis.set_exit_condition(chassis.swing_exit, 100, 3, 500, 7, 500, 500);
  chassis.set_exit_condition(chassis.drive_exit, 80, 50, 300, 150, 500, 500);
}




///
// Drive Example
///
void drive_example() {
  // The first parameter is target inches
  // The second parameter is max speed the robot will drive at
  // The third parameter is a boolean (true or false) for enabling/disabling a slew at the start of drive motions
  // for slew, only enable it when the drive distance is greater then the slew distance + a few inches


  chassis.set_drive_pid(24, DRIVE_SPEED, true);
  chassis.wait_drive();

  chassis.set_drive_pid(-12, DRIVE_SPEED);
  chassis.wait_drive();

  chassis.set_drive_pid(-12, DRIVE_SPEED);
  chassis.wait_drive();
}



///
// Turn Example
///
void turn_example() {
  // The first parameter is target degrees
  // The second parameter is max speed the robot will drive at


  chassis.set_turn_pid(90, 127);
  chassis.wait_drive();

  chassis.set_turn_pid(270, 127);
  chassis.wait_drive();

  chassis.set_turn_pid(0, 127);
  chassis.wait_drive();
}



///
// Combining Turn + Drive
///
void drive_and_turn() {
  chassis.set_drive_pid(24, DRIVE_SPEED, true);
  chassis.wait_drive();

  chassis.set_turn_pid(45, TURN_SPEED);
  chassis.wait_drive();

  chassis.set_turn_pid(-45, TURN_SPEED);
  chassis.wait_drive();

  chassis.set_turn_pid(0, TURN_SPEED);
  chassis.wait_drive();

  chassis.set_drive_pid(-24, DRIVE_SPEED, true);
  chassis.wait_drive();
}



///
// Wait Until and Changing Max Speed
///
void wait_until_change_speed() {
  // wait_until will wait until the robot gets to a desired position


  // When the robot gets to 6 inches, the robot will travel the remaining distance at a max speed of 40
  chassis.set_drive_pid(24, DRIVE_SPEED, true);
  chassis.wait_until(6);
  chassis.set_max_speed(40); // After driving 6 inches at DRIVE_SPEED, the robot will go the remaining distance at 40 speed
  chassis.wait_drive();

  chassis.set_turn_pid(45, TURN_SPEED);
  chassis.wait_drive();

  chassis.set_turn_pid(-45, TURN_SPEED);
  chassis.wait_drive();

  chassis.set_turn_pid(0, TURN_SPEED);
  chassis.wait_drive();

  // When the robot gets to -6 inches, the robot will travel the remaining distance at a max speed of 40
  chassis.set_drive_pid(-24, DRIVE_SPEED, true);
  chassis.wait_until(-6);
  chassis.set_max_speed(40); // After driving 6 inches at DRIVE_SPEED, the robot will go the remaining distance at 40 speed
  chassis.wait_drive();
}



///
// Swing Example
///
void swing_example() {
  // The first parameter is ez::LEFT_SWING or ez::RIGHT_SWING
  // The second parameter is target degrees
  // The third parameter is speed of the moving side of the drive


  chassis.set_swing_pid(ez::LEFT_SWING, 45, SWING_SPEED);
  chassis.wait_drive();

  chassis.set_drive_pid(24, DRIVE_SPEED, true);
  chassis.wait_until(12);

  chassis.set_swing_pid(ez::RIGHT_SWING, 0, SWING_SPEED);
  chassis.wait_drive();
}



///
// Auto that tests everything
///
void combining_movements() {
  chassis.set_drive_pid(24, DRIVE_SPEED, true);
  chassis.wait_drive();

  chassis.set_turn_pid(45, TURN_SPEED);
  chassis.wait_drive();

  chassis.set_swing_pid(ez::RIGHT_SWING, -45, TURN_SPEED);
  chassis.wait_drive();

  chassis.set_turn_pid(0, TURN_SPEED);
  chassis.wait_drive();

  chassis.set_drive_pid(-24, DRIVE_SPEED, true);
  chassis.wait_drive();
}



///
// Interference example
///
void tug (int attempts) {
  for (int i=0; i<attempts-1; i++) {
    // Attempt to drive backwards
    printf("i - %i", i);
    chassis.set_drive_pid(-12, 127);
    chassis.wait_drive();

    // If failsafed...
    if (chassis.interfered) {
      chassis.reset_drive_sensor();
      chassis.set_drive_pid(-2, 20);
      pros::delay(1000);
    }
    // If robot successfully drove back, return
    else {
      return;
    }
  }
}

// If there is no interference, robot will drive forward and turn 90 degrees. 
// If interfered, robot will drive forward and then attempt to drive backwards. 
void interfered_example() {
 chassis.set_drive_pid(24, DRIVE_SPEED, true);
 chassis.wait_drive();

 if (chassis.interfered) {
   tug(3);
   return;
 }

 chassis.set_turn_pid(90, TURN_SPEED);
 chassis.wait_drive();
}



// . . .
// Make your own autonomous functions here!
// . . .


void auton(){
  //toggle and claw close
  claw.move(-100);
  chassis.set_drive_pid(-1, DRIVE_SPEED);
  chassis.wait_drive();
  toggle.move(-100);
  pros::delay(800);
  toggle.move(0);
  lift.move(70);
  pros::delay(50);
  lift.move(0);


  //swign to goal
  chassis.set_swing_pid(ez::LEFT_SWING, 62.5, TURN_SPEED);
  chassis.wait_drive();

  //drive to goal
  lift.move(50);
  pros::delay(100);
  lift.move(0);
  chassis.set_drive_pid(13, 120);
  lift.move(75);
  chassis.wait_drive();
  lift.move(0);

  //lift down
  lift.move(-70);
  pros::delay(700);
  lift.move(0);
  claw.move(127);
  pros::delay(100);
  claw.move(0);

  //drive back and turn
  chassis.set_drive_pid(-19, 127);
  chassis.wait_drive();
  chassis.set_turn_pid(33, 110);
  chassis.wait_drive();

  //drive to scoring element and grab
  chassis.set_drive_pid(33, 127);
  claw.move(127);
  lift.move(-60);
  chassis.wait_drive();
  lift.move(0);
  claw.move(0);
  clawIntakeLeft.move(-127);
  clawIntakeRight.move(-127);
  chassis.set_drive_pid(4, 25);
  chassis.wait_drive();
  claw.move(-127);
  pros::delay(350);
  lift.move(127);
  pros::delay(80);
  lift.move(0);
  chassis.set_drive_pid(10, 127);
  chassis.wait_drive();

  //turn to get other cup
  chassis.set_turn_pid(182, 110);
  chassis.wait_drive();

  //drive to get cup
  chassis.set_drive_pid(20, 127);
  lift.move(60);
  chassis.wait_drive();
  lift.move(0);
  lift.move(-100);
  pros::delay(400);
  lift.move(0);
  claw.move(127);
  pros::delay(150);
  claw.move(0);
  
  //drive to stack
  chassis.set_drive_pid(-20, 120);
  chassis.wait_drive();
  chassis.set_turn_pid(140, 127);
  chassis.wait_drive();
  chassis.set_drive_pid(23, 80);
  lift.move(-60);
  chassis.wait_drive();
  lift.move(0);
  clawIntakeLeft.move(-127);
  clawIntakeRight.move(-127);
  chassis.set_drive_pid(5, 25);
  chassis.wait_drive();
  chassis.set_drive_pid(9, 100);

  //stack cups
  claw.move(-127);
  pros::delay(400);
  claw.move(-20);
  lift.move(55);
  chassis.wait_drive();
  lift.move(0);
  lift.move(86.5);
  chassis.set_turn_pid(264, 110);
  chassis.wait_drive();
  chassis.set_drive_pid(17.5, 120);
  pros::delay(75);
  lift.move(0);
  chassis.wait_drive();
  lift.move(-127);
}


void auton_left(){
  //toggle and claw close
  claw.move(-100);
  // chassis.set_drive_pid(-1, DRIVE_SPEED);
  // chassis.wait_drive();
  toggle.move(-127);
  pros::delay(600);
  toggle.move(0);
  lift.move(70);
  pros::delay(50);
  lift.move(0);

  //swign to goal
  chassis.set_swing_pid(ez::LEFT_SWING, -62, TURN_SPEED);
  chassis.wait_drive();

  //drive to goal
  chassis.set_drive_pid(28, 100);
  lift.move(35);
  chassis.wait_drive();
  lift.move(0);

  //lift down
  lift.move(-80);
  pros::delay(600);
  lift.move(0);
  claw.move(127);
  pros::delay(100);
  claw.move(0);

  chassis.set_drive_pid(-19, DRIVE_SPEED);
  chassis.wait_drive();

  chassis.set_turn_pid(-33, TURN_SPEED);
  chassis.wait_drive();

  chassis.set_drive_pid(34, DRIVE_SPEED);
  claw.move(127);
  lift.move(-60);
  chassis.wait_drive();
  lift.move(0);
  claw.move(0);
  clawIntakeLeft.move(-127);
  clawIntakeRight.move(-127);
  chassis.set_drive_pid(4, 15);
  chassis.wait_drive();
  claw.move(-127);
  pros::delay(400);
  lift.move(127);
  pros::delay(100);
  lift.move(0);
  chassis.set_drive_pid(10, 100);
  chassis.wait_drive();

  chassis.set_turn_pid(-180, TURN_SPEED);
  chassis.wait_drive();


  chassis.set_drive_pid(20, DRIVE_SPEED);
  lift.move(60);
  chassis.wait_drive();
  lift.move(0);
  lift.move(-100);
  pros::delay(600);
  lift.move(0);
  claw.move(127);
  pros::delay(150);
  claw.move(0);

  chassis.set_drive_pid(-18, DRIVE_SPEED);
  chassis.wait_drive();
  chassis.set_turn_pid(-100, TURN_SPEED);
  chassis.wait_drive();
  chassis.set_drive_pid(23, DRIVE_SPEED);
  lift.move(-60);
  chassis.wait_drive();
  lift.move(0);
  clawIntakeLeft.move(-127);
  clawIntakeRight.move(-127);
  chassis.set_drive_pid(4, 20);
  chassis.set_turn_pid(-100, 90);
  chassis.wait_drive();
  chassis.set_drive_pid(15, 90);
  lift.move(60);
  chassis.wait_drive();
  lift.move(0);
  lift.move(-60);
  pros::delay(500);
  lift.move(0);
}

void mirror_test(){
  // toggle and claw close
  claw.move(-100);
  
  toggle.move(-127);
  pros::delay(700);
  toggle.move(0);
  lift.move(70);
  pros::delay(50);
  lift.move(0);

  // swing to left goal
  chassis.set_swing_pid(ez::RIGHT_SWING, -70, 100);
  chassis.wait_drive();

  // drive to goal
  chassis.set_drive_pid(12, 110);
  lift.move(60);
  chassis.wait_drive();
  lift.move(0);

  // lift down
  lift.move(-70);
  pros::delay(700);
  lift.move(0);
  claw.move(127);
  pros::delay(100);
  claw.move(0);

  // drive back and turn
  chassis.set_drive_pid(-19, 120);
  chassis.wait_drive();
  chassis.set_turn_pid(-37, 100);
  chassis.wait_drive();

  // drive to scoring element and grab
  chassis.set_drive_pid(31, 127);
  claw.move(127);
  lift.move(-60);
  chassis.wait_drive();
  lift.move(0);
  claw.move(0);

  clawIntakeLeft.move(-127);
  clawIntakeRight.move(-127);

  chassis.set_drive_pid(4, 25);
  chassis.wait_drive();

  claw.move(-127);
  pros::delay(350);
  lift.move(127);
  pros::delay(80);
  lift.move(0);

  chassis.set_drive_pid(9.5, 127);
  chassis.wait_drive();

  // turn to get other cu
  lift.move(45);
  chassis.set_turn_pid(-180, 90);
  chassis.wait_drive();

  // drive to get cup
  chassis.set_drive_pid(22, 120);
  chassis.wait_drive();
  lift.move(0);

  lift.move(-10);
  pros::delay(400);
  lift.move(0);

  claw.move(127);
  pros::delay(150);
  claw.move(0);

  // drive to stack
  chassis.set_drive_pid(-20, 120);
  chassis.wait_drive();

  chassis.set_turn_pid(-137, 127);
  chassis.wait_drive();

  chassis.set_drive_pid(25, 100);
  lift.move(-80);
  chassis.wait_drive();
  lift.move(0);

  clawIntakeLeft.move(-127);
  clawIntakeRight.move(-127);

  chassis.set_drive_pid(4, 25);
  chassis.wait_drive();

  chassis.set_drive_pid(9, 100);

  // stack cups
  claw.move(-127);
  pros::delay(400);
  claw.move(-20);

  lift.move(90);
  chassis.wait_drive();
  lift.move(0);
  lift.move(50);
  chassis.set_turn_pid(-265, 100);
  chassis.wait_drive();
  lift.move(0);

  chassis.set_drive_pid(18, 127);
  lift.move(75);
  chassis.wait_drive();
  lift.move(0);

  lift.move(-127);

}

void auton_skills_right(){
  //grab pin+spin toggle
  claw.move(90);
  toggle.move(100);
  pros::delay(500);
  toggle.move(0);
  //move to goal
  chassis.set_swing_pid(ez::LEFT_SWING, 62.5, TURN_SPEED);
  chassis.wait_drive();
  lift.move(50);
  pros::delay(100);
  lift.move(0);
  chassis.set_drive_pid(13, 120);
  lift.move(75);
  chassis.wait_drive();
  lift.move(0);
 lift.move(-70);
  pros::delay(700);
  lift.move(0);
  claw.move(127);
  pros::delay(100);
  claw.move(0);

  //drive back and turn
  chassis.set_drive_pid(-19, 127);
  chassis.wait_drive();
  chassis.set_turn_pid(33, 110);
  chassis.wait_drive();

  //drive to scoring element and grab
  chassis.set_drive_pid(33, 127);
  claw.move(127);
  lift.move(-60);
  chassis.wait_drive();
  lift.move(0);
  claw.move(0);
  clawIntakeLeft.move(-127);
  clawIntakeRight.move(-127);
  chassis.set_drive_pid(4, 25);
  chassis.wait_drive();
  claw.move(-127);
  pros::delay(350);
  lift.move(127);
  pros::delay(80);
  lift.move(0);
  chassis.set_drive_pid(10, 127);
  chassis.wait_drive();

  //turn to get other cup
  chassis.set_turn_pid(182, 110);
  chassis.wait_drive();

  //drive to get cup
  chassis.set_drive_pid(20, 127);
  lift.move(60);
  chassis.wait_drive();
  lift.move(0);
  lift.move(-100);
  pros::delay(400);
  lift.move(0);
  claw.move(127);
  pros::delay(150);
  claw.move(0);
  
  //drive to stack
  chassis.set_drive_pid(-20, 120);
  chassis.wait_drive();
  chassis.set_turn_pid(140, 127);
  chassis.wait_drive();
  chassis.set_drive_pid(23, 80);
  lift.move(-60);
  chassis.wait_drive();
  lift.move(0);
  clawIntakeLeft.move(-127);
  clawIntakeRight.move(-127);
  chassis.set_drive_pid(5, 25);
  chassis.wait_drive();
  chassis.set_drive_pid(9, 100);

  //stack cups
  claw.move(-127);
  pros::delay(400);
  claw.move(-20);
  lift.move(55);
  chassis.wait_drive();
  lift.move(0);
  lift.move(86.5);
  chassis.set_turn_pid(264, 110);
  chassis.wait_drive();
  chassis.set_drive_pid(17.5, 120);
  pros::delay(75);
  lift.move(0);
  chassis.wait_drive();
  lift.move(-127);
  pros::delay(500);
  lift.move(0);

  //cone 4
  //go to loader
  chassis.set_drive_pid(-19, DRIVE_SPEED);
  chassis.wait_drive();
  chassis.set_turn_pid(-100, TURN_SPEED);
  chassis.wait_drive();
  chassis.set_drive_pid(25, DRIVE_SPEED);
  chassis.wait_drive();

  //grab cup
  claw.move(90);
  pros::delay(500);
  claw.move(0);
  clawIntakeLeft.move(90);
  clawIntakeRight.move(90);

  //lift move up while move
  lift.move(25);

  //go back to the scoring element
  chassis.set_drive_pid(-25, DRIVE_SPEED);
  chassis.wait_drive();
  chassis.set_turn_pid(100, TURN_SPEED);
  chassis.wait_drive();
  chassis.set_drive_pid(19, DRIVE_SPEED);
  chassis.wait_drive();
  
  //lift down
  lift.move(0);
  lift.move(-100);
  pros::delay(150);
  claw.move(-100);
  pros::delay(100);
  lift.move(0);
  claw.move(0);

  //cone 5
  //drive back to loader
  chassis.set_drive_pid(-19, DRIVE_SPEED);
  chassis.wait_drive();
  chassis.set_turn_pid(-100,TURN_SPEED);
  chassis.wait_drive();
  chassis.set_drive_pid(20, DRIVE_SPEED);
  chassis.wait_drive();

  //grab pin and lift
  claw.move(90);
  pros::delay(300);
  claw.move(0);
  clawIntakeLeft.move(90);
  clawIntakeRight.move(90);
  lift.move(20);

  //move back to loader
  chassis.set_drive_pid(-20, DRIVE_SPEED);
  chassis.wait_drive();
  chassis.set_turn_pid(100, TURN_SPEED);
  chassis.wait_drive();
  chassis.set_drive_pid(19, DRIVE_SPEED);
  chassis.wait_drive();

  //lift down
  lift.move(-90);
  claw.move(-50);
  pros::delay(250);
  claw.move(0);
  lift.move(0);

  //cone 6(pin for the other cup)
  //drive to loader
  chassis.set_drive_pid(-19, DRIVE_SPEED);
  chassis.wait_drive();
  chassis.set_turn_pid(-100, TURN_SPEED);
  chassis.wait_drive();
  chassis.set_drive_pid(20, DRIVE_SPEED);
  chassis.wait_drive();

  //grab pin
  lift.move(25);
  pros::delay(20);
  lift.move(0);
  claw.move(-90);
  pros::delay(200);
  claw.move(0);

  //lift and claw move constantly
  lift.move(10);
  clawIntakeLeft.move(-90);
  clawIntakeRight.move(-90);

  //drive to scoring element
  chassis.set_drive_pid(-10, 25);
  chassis.wait_drive();
  chassis.set_turn_pid(-160, TURN_SPEED);
  chassis.wait_drive();
  chassis.set_drive_pid(20, DRIVE_SPEED);
  chassis.wait_drive();
  
  //lift down
  lift.move(-20);
  claw.move(70);
  pros::delay(150);
  claw.move(0);
  lift.move(0);

  //cone 7
  //to loader
  chassis.set_drive_pid(-15, DRIVE_SPEED);
  chassis.wait_drive();
  chassis.set_turn_pid(100, TURN_SPEED);
  chassis.wait_drive();
  chassis.set_drive_pid(10, DRIVE_SPEED);
  chassis.wait_drive();
  
  //grab cup
  lift.move(-50);
  pros::delay(100);
  lift.move(0);
  claw.move(-90);
  pros::delay(100);
  claw.move(0);

  //sustained movement of lift and claw
  clawIntakeLeft.move(-90);
  clawIntakeRight.move(-90);
  lift.move(20);

  //drive back to scoring element
  chassis.set_drive_pid(-10, DRIVE_SPEED);
  chassis.wait_drive();
  chassis.set_turn_pid(-100, TURN_SPEED);
  chassis.wait_drive();
  chassis.set_drive_pid(20, DRIVE_SPEED);
  chassis.wait_drive();

  //take toggle
  //drive to back
  chassis.set_drive_pid(-10, DRIVE_SPEED);
  chassis.wait_drive();
  chassis.set_turn_pid(90, TURN_SPEED);
  chassis.wait_drive();
  chassis.set_drive_pid(17, DRIVE_SPEED);
  chassis.wait_drive();

  //turn and drive to toggle
  chassis.set_turn_pid(-90, TURN_SPEED);
  chassis.wait_drive();
  chassis.set_drive_pid(34, DRIVE_SPEED);
  chassis.wait_drive();
  
  //turn so back face toggle and drive backward so touch toggle
  chassis.set_turn_pid(-90, TURN_SPEED);
  chassis.wait_drive();
  chassis.set_drive_pid(-5, 127);
  chassis.wait_drive();

  //turn toggle
  toggle.move(-100);
  pros::delay(600);
  toggle.move(0);
}

///
// Drivetrain motor check
///
// Spins every drive motor forward at the same voltage, measures each one, and prints a report.
// Put the robot on a stand with the wheels off the ground, or give it about 4 feet of room in front.
// Full report goes to the PROS terminal; a short summary shows on the controller screen.
void drivetrain_test() {
  const int TEST_VOLTAGE = 8000;  // millivolts (12000 is full power)
  const int SPIN_UP_TIME = 700;   // ms to reach steady speed before measuring
  const int SAMPLES = 10;         // readings averaged per motor, 20 ms apart

  struct Reading {
    const char* side;
    int port;
    bool connected;
    double velocity;  // rpm, averaged
    double current;   // mA, averaged
    double temp;      // degrees C
  };
  std::vector<Reading> readings;
  for (auto& m : chassis.left_motors)  readings.push_back({"L", m.get_port(), true, 0, 0, 0});
  for (auto& m : chassis.right_motors) readings.push_back({"R", m.get_port(), true, 0, 0, 0});

  // Collect every drive motor in the same order as the readings
  std::vector<pros::Motor*> motors;
  for (auto& m : chassis.left_motors)  motors.push_back(&m);
  for (auto& m : chassis.right_motors) motors.push_back(&m);

  // Spin everything forward
  for (auto m : motors) m->move_voltage(TEST_VOLTAGE);
  pros::delay(SPIN_UP_TIME);

  // Sample each motor while spinning
  for (int s = 0; s < SAMPLES; s++) {
    for (size_t i = 0; i < motors.size(); i++) {
      double vel = motors[i]->get_actual_velocity();
      if (vel == PROS_ERR_F) {
        readings[i].connected = false;
        continue;
      }
      readings[i].velocity += vel / SAMPLES;
      readings[i].current += motors[i]->get_current_draw() / (double)SAMPLES;
    }
    pros::delay(20);
  }

  // Stop
  for (auto m : motors) m->move_voltage(0);

  for (size_t i = 0; i < motors.size(); i++) {
    readings[i].temp = motors[i]->get_temperature();
    if (readings[i].temp == PROS_ERR_F) readings[i].connected = false;
  }

  // Averages for comparison
  double left_sum = 0, right_sum = 0;
  int left_n = 0, right_n = 0;
  for (auto& r : readings) {
    if (!r.connected) continue;
    if (r.side[0] == 'L') { left_sum += r.velocity; left_n++; }
    else                  { right_sum += r.velocity; right_n++; }
  }
  double left_avg = left_n ? left_sum / left_n : 0;
  double right_avg = right_n ? right_sum / right_n : 0;
  double all_avg = (left_n + right_n) ? (left_sum + right_sum) / (left_n + right_n) : 0;

  // Print the report
  printf("\n===== DRIVETRAIN TEST (%d mV) =====\n", TEST_VOLTAGE);
  printf("Side Port   RPM    mA   Temp  Status\n");
  int problems = 0;
  char first_problem[20] = "";
  for (auto& r : readings) {
    const char* status = "OK";
    if (!r.connected)                    status = "DISCONNECTED";
    else if (r.velocity < 0)             status = "BACKWARDS (check port sign)";
    else if (r.velocity < 0.85 * all_avg) status = "SLOW (friction or bad motor)";
    else if (r.temp >= 55)               status = "HOT (let it cool)";

    if (r.connected)
      printf(" %s   %3d  %5.0f  %4.0f  %4.0fC  %s\n", r.side, r.port, r.velocity, r.current, r.temp, status);
    else
      printf(" %s   %3d     --    --     --  %s\n", r.side, r.port, status);

    if (status[0] != 'O') {
      if (problems == 0) snprintf(first_problem, sizeof(first_problem), "P%d %.12s", r.port, status);
      problems++;
    }
  }
  printf("Left avg: %.0f rpm   Right avg: %.0f rpm\n", left_avg, right_avg);

  // A robot curves toward its slower side
  double diff = left_avg - right_avg;
  if (std::abs(diff) > 0.05 * all_avg) {
    printf("%s side is %.0f rpm slower: robot will drift %s.\n",
           diff > 0 ? "Right" : "Left", std::abs(diff), diff > 0 ? "RIGHT" : "LEFT");
  } else {
    printf("Sides are balanced.\n");
  }
  printf("===================================\n");

  // Short summary on the controller (it needs ~50 ms between prints)
  master.clear();
  pros::delay(60);
  master.print(0, 0, "L:%4.0f R:%4.0f", left_avg, right_avg);
  pros::delay(60);
  if (problems == 0) master.print(1, 0, "ALL MOTORS OK");
  else               master.print(1, 0, "%d PROBLEM(S)", problems);
  pros::delay(60);
  if (problems > 0) master.print(2, 0, "%s", first_problem);
  pros::delay(60);
}
