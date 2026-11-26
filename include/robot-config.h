using namespace vex;

extern brain Brain;

// VEXcode devices
extern motor left_base_1;
extern motor left_base_2;
extern motor right_base_1;
extern motor right_base_2;
extern limit lift_limit;
extern motor ring_intake;
extern motor lift_mtr;
extern digital_out base_air;
extern digital_out hig_intake_air;
extern motor left_base_3;
extern motor right_base_3;
extern digital_out low_intake_air;
extern digital_out low_intake_mod_air;
extern motor low_ring_intake;
extern motor flywheel2;
extern limit deepdarkfantasy;
extern inertial Inertial3;
extern inertial Inertial4;
extern distance Distance13;
extern distance BACKDIS;
extern distance Distance15;
extern controller Controller1;
extern motor develop;

/**
 * Used to initialize code/tasks/devices added using tools in VEXcode Pro.
 * 
 * This should be called at the start of your int main function.
 */
void  vexcodeInit( void );