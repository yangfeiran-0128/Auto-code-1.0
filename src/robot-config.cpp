#include "vex.h"

using namespace vex;
using signature = vision::signature;
using code = vision::code;

// A global instance of brain used for printing to the V5 Brain screen
brain  Brain;

// VEXcode device constructors
motor left_base_1 = motor(PORT1, ratio18_1, false);
motor left_base_2 = motor(PORT2, ratio18_1, false);
motor right_base_1 = motor(PORT8, ratio18_1, true);
motor right_base_2 = motor(PORT9, ratio18_1, true);
limit lift_limit = limit(Brain.ThreeWirePort.C);
motor ring_intake = motor(PORT13, ratio18_1, false);
motor lift_mtr = motor(PORT7, ratio18_1, false);
digital_out base_air = digital_out(Brain.ThreeWirePort.G);
digital_out hig_intake_air = digital_out(Brain.ThreeWirePort.B);
motor left_base_3 = motor(PORT6, ratio18_1, true);
motor right_base_3 = motor(PORT12, ratio18_1, true);
digital_out low_intake_air = digital_out(Brain.ThreeWirePort.H);
digital_out low_intake_mod_air = digital_out(Brain.ThreeWirePort.A);
motor low_ring_intake = motor(PORT11, ratio18_1, true);
motor flywheel2 = motor(PORT17, ratio18_1, true);
limit deepdarkfantasy = limit(Brain.ThreeWirePort.D);
inertial Inertial3 = inertial(PORT21);
inertial Inertial4 = inertial(PORT18);
distance Distance13 = distance(PORT14);
distance BACKDIS = distance(PORT19);
distance Distance15 = distance(PORT15);
controller Controller1 = controller(primary);
motor develop = motor(PORT4, ratio18_1, false);

// VEXcode generated functions
// define variable for remote controller enable/disable
bool RemoteControlCodeEnabled = true;

/**
 * Used to initialize code/tasks/devices added using tools in VEXcode Pro.
 * 
 * This should be called at the start of your int main function.
 */
void vexcodeInit( void ) {
  // nothing to initialize
}