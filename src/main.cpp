/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       VEX                                                       */
/*    Created:      Thu Sep 26 2019                                           */
/*    Description:  Competition Template                                      */
/*                                                                            */
/*----------------------------------------------------------------------------*/

// ---- START VEXCODE CONFIGURED DEVICES ----
// Robot Configuration:
// [Name]               [Type]        [Port(s)]
// left_base_1          motor         1               
// left_base_2          motor         2               
// right_base_1         motor         8               
// right_base_2         motor         9               
// lift_limit           limit         C               
// ring_intake          motor         13              
// lift_mtr             motor         7               
// base_air             digital_out   G               
// hig_intake_air       digital_out   B               
// left_base_3          motor         6               
// right_base_3         motor         12              
// low_intake_air       digital_out   H               
// low_intake_mod_air   digital_out   A               
// low_ring_intake      motor         11              
// flywheel2            motor         17              
// deepdarkfantasy      limit         D               
// Inertial3            inertial      21              
// Inertial4            inertial      18              
// Distance13           distance      14              
// BACKDIS              distance      19              
// Distance15           distance      15              
// Controller1          controller                    
// develop              motor         4               
// ---- END VEXCODE CONFIGURED DEVICES ----

#include "vex.h"
vex::motor L1 = vex::motor(vex::PORT9, false);
vex::motor L2 = vex::motor(vex::PORT8, false);
vex::motor L3 = vex::motor(vex::PORT10, false);

vex::motor R1 = vex::motor(vex::PORT4, false);
vex::motor R2 = vex::motor(vex::PORT6, false);
vex::motor R3 = vex::motor(vex::PORT5, false);

using namespace vex;

// vex::competition    Competition;

/*---------------------------------------------------------------------------*/
/*                          Pre-Autonomous Functions                         */
/*                                                                           */
/*  You may want to perform some actions before the competition starts.      */
/*  Do them in the following function.  You must return from this function   */
/*  or the autonomous and usercontrol tasks will not be started.  This       */
/*  function is only called once after the cortex has been powered on and    */
/*  not every time that the robot is disabled.                               */
/*---------------------------------------------------------------------------*/
int autonomousSelection = -1;
void throw_(double pwr) {
  double pwr_ = pwr * 0.12;
  flywheel2.spin(fwd, pwr_, volt);
  
 
}
// collect data for on screen button
typedef struct _button {
  int xpos;
  int ypos;
  int width;
  int height;
  bool state;
  vex::color color;
  const char *label;
} button;

// Button definitions
button buttons[] = {{30, 30, 60, 60, false, 0xFF0000, "ZMB-1"},
                    {150, 30, 60, 60, false, 0xFF0000, "ZMB-2"},
                    {270, 30, 60, 60, false, 0xFF0000, "ZMB-3"},
                    {390, 30, 60, 60, false, 0xFF0000, "Program Skill "},
                    {30, 150, 60, 60, false, 0x0000FF, "ZMB-1"},
                    {150, 150, 60, 60, false, 0x0000FF, "ZMB-2"},
                    {270, 150, 60, 60, false, 0x0000FF, "ZMB-3"},
                    {390, 150, 60, 60, false, 0x0000FF, "B4"}};

// forward ref
void displayButtonControls(int index, bool pressed);

/*-----------------------------------------------------------------------------*/
/** @brief      Check if touch is inside button */
/*-----------------------------------------------------------------------------*/
int findButton(int16_t xpos, int16_t ypos) {
  int nButtons = sizeof(buttons) / sizeof(button);

  for (int index = 0; index < nButtons; index++) {
    button *pButton = &buttons[index];
    if (xpos < pButton->xpos || xpos > (pButton->xpos + pButton->width))
      continue;

    if (ypos < pButton->ypos || ypos > (pButton->ypos + pButton->height))
      continue;

    return (index);
  }
  return (-1);
}
/*-----------------------------------------------------------------------------*/
/** @brief      Init button states */
/*-----------------------------------------------------------------------------*/
void initButtons() {
  int nButtons = sizeof(buttons) / sizeof(button);

  for (int index = 0; index < nButtons; index++) {
    buttons[index].state = false;
  }
}

/*-----------------------------------------------------------------------------*/
/** @brief      Screen has been touched */
/*-----------------------------------------------------------------------------*/
void userTouchCallbackPressed() {
  int index;
  int xpos = Brain.Screen.xPosition();
  int ypos = Brain.Screen.yPosition();

  if ((index = findButton(xpos, ypos)) >= 0) {
    displayButtonControls(index, true);
  }
}

/*-----------------------------------------------------------------------------*/
/** @brief      Screen has been (un)touched */
/*-----------------------------------------------------------------------------*/
void userTouchCallbackReleased() {
  int index;
  int xpos = Brain.Screen.xPosition();
  int ypos = Brain.Screen.yPosition();

  if ((index = findButton(xpos, ypos)) >= 0) {
    // clear all buttons to false, ie. unselected
    initButtons();

    // now set this one as true
    buttons[index].state = true;

    // save as auton selection
    autonomousSelection = index;

    displayButtonControls(index, false);
  }
}
int abc=1;
int ringC=0;
int throwmode=0;
/*-----------------------------------------------------------------------------*/
/** @brief      Draw all buttons */
/*-----------------------------------------------------------------------------*/
void displayButtonControls(int index, bool pressed) {
  vex::color c;
  Brain.Screen.setPenColor(vex::color(0xe0e0e0));

  for (int i = 0; i < sizeof(buttons) / sizeof(button); i++) {

    if (buttons[i].state)
      c = buttons[i].color;
    else
      c = vex::color::black;

    Brain.Screen.setFillColor(c);

    // button fill
    if (i == index && pressed == true) {
      c = c + 0x404040;
      Brain.Screen.drawRectangle(buttons[i].xpos, buttons[i].ypos,
                                 buttons[i].width, buttons[i].height, c);
    } else
      Brain.Screen.drawRectangle(buttons[i].xpos, buttons[i].ypos,
                                 buttons[i].width, buttons[i].height);

    // outline
    Brain.Screen.drawRectangle(buttons[i].xpos, buttons[i].ypos,
                               buttons[i].width, buttons[i].height,
                               vex::color::transparent);

    // draw label
    if (buttons[i].label != NULL)
      Brain.Screen.printAt(buttons[i].xpos + 8,
                           buttons[i].ypos + buttons[i].height - 8,
                           buttons[i].label);
  }
}
using namespace vex;

// A global instance of competition
competition Competition;

// define your global instances of motors and other devices here

/*---------------------------------------------------------------------------*/
/*                          Pre-Autonomous Functions                         */
/*                                                                           */
/*  You may want to perform some actions before the competition starts.      */
/*  Do them in the following function.  You must return from this function   */
/*  or the autonomous and usercontrol tasks will not be started.  This       */
/*  function is only called once after the V5 has been powered on and        */
/*  not every time that the robot is disabled.                               */
/*---------------------------------------------------------------------------*/

void pre_auton(void) {
  // Initializing Robot Configuration. DO NOT REMOVE!
  vexcodeInit();
  Inertial4.calibrate();
      Inertial3.calibrate();
      waitUntil(!Inertial4.isCalibrating()&&!Inertial3.isCalibrating());
      Inertial4.setHeading(0,degrees);
      Inertial3.setHeading(0,degrees);
      
      
      
  // All activities that occur before the competition starts
  // Example: clearing encoders, setting servo positions, ...
}
void EncoderReset() {
  L1.resetRotation();
  L2.resetRotation();
  L3.resetRotation();
  R1.resetRotation();
  R2.resetRotation();
  R3.resetRotation();
}

void encodeturn(int dist_deg, double power, int time, bool rev) {
  EncoderReset();
  // int motor_degs = LeftRun1.rotation(rotationUnits::deg);
  double deg_to_rotate = (250 * dist_deg) / 90;
  if (rev == false) {
    L1.spin(vex::directionType::fwd);
    L1.spin(vex::directionType::rev);
    L1.spin(vex::directionType::rev);
    L1.spin(vex::directionType::fwd);
    L1.spin(vex::directionType::rev);
    L1.spin(vex::directionType::rev);

    L1.rotateTo(deg_to_rotate, vex::rotationUnits::deg, power,
                vex::velocityUnits::pct, false);
    L2.rotateTo(deg_to_rotate, vex::rotationUnits::deg, power,
                vex::velocityUnits::pct, false);
    L3.rotateTo(-deg_to_rotate, vex::rotationUnits::deg, power,
                vex::velocityUnits::pct, false);
    R1.rotateTo(-deg_to_rotate, vex::rotationUnits::deg, power,
                vex::velocityUnits::pct, false);
    R2.rotateTo(-deg_to_rotate, vex::rotationUnits::deg, power,
                vex::velocityUnits::pct, false);
    R3.rotateTo(-deg_to_rotate, vex::rotationUnits::deg, power,
                vex::velocityUnits::pct, false);
    vex::task::sleep(time);
  }
  else if (rev == true) {
    L1.spin(vex::directionType::rev);
    L1.spin(vex::directionType::fwd);
    L1.spin(vex::directionType::fwd);
    L1.spin(vex::directionType::rev);
    L1.spin(vex::directionType::fwd);
    L1.spin(vex::directionType::fwd);

    L1.rotateTo(-deg_to_rotate, vex::rotationUnits::deg, power,
                vex::velocityUnits::pct, false);
    L2.rotateTo(-deg_to_rotate, vex::rotationUnits::deg, power,
                vex::velocityUnits::pct, false);
    L3.rotateTo(deg_to_rotate, vex::rotationUnits::deg, power,
                vex::velocityUnits::pct, false);
    R1.rotateTo(deg_to_rotate, vex::rotationUnits::deg, power,
                vex::velocityUnits::pct, false);
    R2.rotateTo(deg_to_rotate, vex::rotationUnits::deg, power,
                vex::velocityUnits::pct, false);
    R3.rotateTo(deg_to_rotate, vex::rotationUnits::deg, power,
                vex::velocityUnits::pct, false);
    vex::task::sleep(time);
  }
}

int powerful() {
  int epower = 0;
  for (int *power = &epower; *power < 100; *power += *power) {
    epower = *power + epower;
    if (epower >= 100)
      break;
  }
  return (0);
}

void developing(int pwr_){
  double pwr=pwr_*12/100;
  develop.spin(directionType::fwd,pwr,voltageUnits::volt);

}

void encodemove(int deg, double end_power, int time, bool rev) {
  EncoderReset();
  double deg_to_rotate = deg;
  if (rev == false) {
    L1.rotateFor(deg_to_rotate, vex::rotationUnits::deg, end_power,
                 vex::velocityUnits::pct, false);
    L2.rotateFor(deg_to_rotate, vex::rotationUnits::deg, end_power,
                 vex::velocityUnits::pct, false);
    L3.rotateFor(-deg_to_rotate, vex::rotationUnits::deg, end_power,
                 vex::velocityUnits::pct, false);
    R1.rotateFor(deg_to_rotate, vex::rotationUnits::deg, end_power,
                 vex::velocityUnits::pct, false);
    R2.rotateFor(deg_to_rotate, vex::rotationUnits::deg, end_power,
                 vex::velocityUnits::pct, false);
    R3.rotateFor(deg_to_rotate, vex::rotationUnits::deg, end_power,
                 vex::velocityUnits::pct, false);
  } else {
    L1.rotateFor(deg_to_rotate, vex::rotationUnits::deg, end_power,
                 vex::velocityUnits::pct, false);
    L2.rotateFor(deg_to_rotate, vex::rotationUnits::deg, end_power,
                 vex::velocityUnits::pct, false);
    L3.rotateFor(deg_to_rotate, vex::rotationUnits::deg, end_power,
                 vex::velocityUnits::pct, false);
    R1.rotateFor(deg_to_rotate, vex::rotationUnits::deg, end_power,
                 vex::velocityUnits::pct, false);
    R2.rotateFor(deg_to_rotate, vex::rotationUnits::deg, end_power,
                 vex::velocityUnits::pct, false);
    R3.rotateFor(-deg_to_rotate, vex::rotationUnits::deg, end_power,
                 vex::velocityUnits::pct, false);
  }
  vex::task::sleep(time);
}
void move(double power) {
  double power_ = power * 12.0 / 127;
  L1.spin(directionType::fwd, power_, voltageUnits::volt);
  L2.spin(directionType::fwd, power_, voltageUnits::volt);
  L3.spin(vex::directionType::rev, power, vex::velocityUnits::pct);
  R1.spin(directionType::fwd, power_, voltageUnits::volt);
  R2.spin(directionType::fwd, power_, voltageUnits::volt);
  R3.spin(vex::directionType::fwd, power, vex::velocityUnits::pct);
}

int sgn(double d) {
  if (d < 0)
    return -1;
  else if (d == 0)
    return 0;
  else
    return 1;
}
void turn(int turnpwm, int forwardpwm) {
  float turnpower = turnpwm * 12 / 127;
  float forwardpower = forwardpwm * 12 / 127;
  left_base_1.spin(directionType::fwd, forwardpower - turnpower,
                   voltageUnits::volt);
  left_base_2.spin(directionType::fwd, forwardpower - turnpower,
                   voltageUnits::volt);
  left_base_3.spin(directionType::fwd, forwardpower - turnpower,
                   voltageUnits::volt);
  right_base_1.spin(directionType::fwd, forwardpower + turnpower,
                    voltageUnits::volt);
  right_base_2.spin(directionType::fwd, forwardpower + turnpower,
                    voltageUnits::volt);
  right_base_3.spin(directionType::fwd, forwardpower + turnpower,
                    voltageUnits::volt);
}
// void turn_gyro(float target)
// {
//   int timeused = 0;
//   float kp = 3;//3.0
//   
//   float error = target - GyorH.rotation();
//   bool arrived;
//   float timetol = fabs(error) < 300 ? 700 : fabs(error) * 1.2;//2.7
//   float pow;
//   lasterror = error;
//   arrived = error == 0;
//   while (!arrived)
//   {
//     timeused += 10;
//     error = target - GyorH.rotation();
//     if (timeused > timetol){arrived = true;} pow = kp * error ;
//     turn(pow,0);
//     /*
//     leftrun1.move_velocity(pow);
//     leftrun2.move_velocity(pow);

//     rightrun1.move_velocity(-pow);
//     rightrun2.move_velocity(-pow);
//     */
//     task::sleep(10);
//   }
//   turn(0, 0);
// }
void forward_(double leftpower, double rightpower) {
  double left = leftpower * 12 / 100;
  double right = rightpower * 12 / 100;
  left_base_1.spin(directionType::fwd, left, voltageUnits::volt);
  left_base_2.spin(directionType::fwd, left, voltageUnits::volt);
  left_base_3.spin(directionType::fwd, left, voltageUnits::volt);
  right_base_1.spin(directionType::fwd, right, voltageUnits::volt);
  right_base_2.spin(directionType::fwd, right, voltageUnits::volt);
  right_base_3.spin(directionType::fwd, right, voltageUnits::volt);
}
void forward_no_gyro(double enc , double power)
{
  //bool finish;
  int time=0;
  float menc;
  EncoderReset();
  //int timeout_ =enc<300?500:enc*1.5;
  while(true)
  {
    time += 1;
    menc = (left_base_1.rotation(rotationUnits::deg) +
    right_base_2.rotation(rotationUnits::deg) +
    right_base_1.rotation(rotationUnits::deg) +
    right_base_2.rotation(rotationUnits::deg))/4; 
    //if (time>timeout){finish = true;}
    if (fabs(enc)-fabs(menc)<3 )
    {
      break;
    }
    if (enc > 0)
    {
      forward_(power,power);
    }
    else
    {
      forward_(-power,-power);
    }
    task::sleep(1);
  }
  forward_(0,0);
}
int min (int a, int b){
  if(a>b){
    return b;
  }else {
  return a;
  }
}
void move(double forward, double turn) {
  double fwd_ = forward * 0.12;
  double turn_ = turn * 0.12;
  if(turn_>5||turn_<-5){
    fwd_=fwd_*0.8571;
  }
  left_base_1.spin(fwd, fwd_ - 0.75*turn_, volt);
  left_base_2.spin(fwd, fwd_ - 0.75*turn_, volt);
  left_base_3.spin(fwd, fwd_ - 0.75*turn_, volt);
  right_base_1.spin(fwd, fwd_ + 0.75*turn_, volt);
  right_base_2.spin(fwd, fwd_ + 0.75*turn_, volt);
  right_base_3.spin(fwd, fwd_ + 0.75*turn_, volt);
}
void ring(double pwr) {
  double pwr_ = pwr * 0.12;
  ring_intake.spin(fwd, pwr_, volt);
  low_ring_intake.spin(fwd, pwr_, volt);
}
void flywheel(double pwr) {
  double pwr_ = pwr * 0.12;
  lift_mtr.spin(fwd, pwr_, volt);
  flywheel2.spin(fwd, pwr_, volt);
 
}

void rroll(double pwr) {
  double pwr_ = pwr * 0.12;
  low_ring_intake.spin(fwd, pwr_, volt);
 
}

void lift(double pwr) {
  double pwr_ = pwr * 0.12;
  lift_mtr.spin(fwd, pwr_, volt);
}

void LEFTSPINpid(float Target,float Time,int Maxspeed){
  float cur,err,lasterr,accerr=0.00,out,pout,iout,dout;
  Brain.resetTimer();
   left_base_1.resetRotation();
  while(Brain.Timer.time()<Time){
    cur=(Inertial3.angle(deg)+Inertial4.angle(deg))/2;
    lasterr=err;
    err=Target-cur;
    if(cur/Target>0.9){ //could change this data to control where ki start to affect the motion
      accerr+=err;
    }
    pout=1.2*err;
    iout=0.03*accerr;
    dout=0.5*(err-lasterr);// kp,kd,ki could be adjusted according to the mass of the robot
    out=pout+iout+dout;
    if(out>Maxspeed){
      out=Maxspeed;
    }
    forward_(-out,out);
    if(err<10){
      break;
    }
    wait(20,msec);
  }
  left_base_1.stop();
  left_base_2.stop();
  left_base_3.stop();
  right_base_1.stop();
  right_base_2.stop();
  right_base_3.stop();  
}

void RIGHTSPINpid(float Target,float Time,int Maxspeed,float kp, float ki,float kd){
  float cur,err,lasterr,accerr=0.00,out,pout,iout,dout;
  Brain.resetTimer();
  
  while(Brain.Timer.time()<Time){
    cur=Target=(Inertial3.angle(deg)+Inertial4.angle(deg))/2;
    lasterr=err;
    err=Target-cur;
    if(cur/Target>0.9){ //could change this data to control where ki start to affect the motion
      accerr+=err;
    }
    pout=kp*err;
    iout=ki*accerr;
    dout=kd*(err-lasterr);// kp,kd,ki could be adjusted according to the mass of the robot
    out=pout+iout+dout;
    if(out>Maxspeed){
      out=Maxspeed;
    }
    forward_(out,-out);
    
    wait(20,msec);
  }
  left_base_1.stop();
  left_base_2.stop();
  left_base_3.stop();
  right_base_1.stop();
  right_base_2.stop();
  right_base_3.stop();  
}
void basecoast(){

  left_base_1.setStopping(hold);
  left_base_2.setStopping(hold);
  left_base_3.setStopping(hold);
  right_base_1.setStopping(hold);
  right_base_2.setStopping(hold);
  right_base_3.setStopping(hold);
}
void shit(double pwr){
  double pwr_ = pwr * 0.12;
  
}
float abs_(float a){
  if(a<0){
    return -a;
  }else {
  return a;
  }
}
float htmp=0;
bool iner2=0;
bool iner1=0;

float getHeading()
{
  float x1 = Inertial3.rotation();
  float x2 = Inertial4.rotation();
	float avgg = (x1+x2)/2;
	htmp=htmp/2+avgg;
	if(abs_(x1-x2)>10) 
	{
		if(abs_(Inertial3.rotation()-htmp)>abs_(Inertial4.rotation()-htmp)&&iner2==true)iner1 = false;
		else if(iner1==true)iner2 = false;		
	}
	if(iner1&&iner2)return avgg;
	else if(iner1) return x1;
	else return x2;
}

void GOBACKpid(float Target,float Time,int Maxspeed, bool frontistruebackisfalse){
  float cur,err,lasterr,accerr=0.00,out,pout,iout,dout;
  Brain.resetTimer();
  while(Brain.Timer.time()<Time){
    if(frontistruebackisfalse){
    cur=Distance13.objectDistance(mm);
    }else {
    cur=BACKDIS.objectDistance(mm);
    }
    
    lasterr=err;
    if(frontistruebackisfalse){
    err=Target-cur;
    }else {
    err=cur-Target;
    }
    if(cur/Target>0.9){ //could change this data to control where ki start to affect the motion
      accerr+=err;
    }
    pout=0.4*err;
    iout=0.03*accerr;
    dout=0.8*(err-lasterr);// kp,kd,ki could be adjusted according to the mass of the robot
    out=pout+iout+dout;
    if(out>Maxspeed){
      out=Maxspeed;
    }
    forward_(-out,-0.95*out);
    
    wait(20,msec);
  }
  
  left_base_1.stop();
  left_base_2.stop();
  left_base_3.stop();
  right_base_1.stop();
  right_base_2.stop();
  right_base_3.stop();  
}
void Rollingggg(int spd){
   double turn_ =  spd * 0.12;
  low_ring_intake.spin(fwd, turn_, percent);//Change here
}
void GOpid(float Target,float Time,int Maxspeed,float kp, float ki,float kd){
  float cur,err,lasterr,accerr=0.00,out,pout,iout,dout;
  Brain.resetTimer();
   left_base_1.resetRotation();
   left_base_2.resetRotation();
   right_base_1.resetRotation();
   right_base_2.resetRotation();
  while(Brain.Timer.time(msec)<Time){
    cur=(left_base_1.rotation(deg)+left_base_2.rotation(deg)+right_base_1.rotation(deg)+right_base_2.rotation(deg))/4;
    lasterr=err;
    err=Target-cur;
    if(cur/Target>0.9){ //could change this data to control where ki start to affect the motion
      accerr+=err;
    }
    pout=kp*err;
    iout=ki*accerr;
    if(Target/3>err)
    {
      dout=kd*(err-lasterr);
      }else{
        dout=0;
        }// kp,kd,ki could be adjusted according to the mass of the robot
    out=pout+iout+dout;
    if(out>Maxspeed){
      out=Maxspeed;
    }
    forward_(0.9*out,out);
   
    wait(20,msec);
  }
  left_base_1.stop();
  left_base_2.stop();
  left_base_3.stop();
  right_base_1.stop();
  right_base_2.stop();
  right_base_3.stop();  
}
void GOdispid(float Target,float Time,int Maxspeed){
  float cur,err,lasterr,accerr=0.00,out,pout,iout,dout;
  Brain.resetTimer();
   left_base_1.resetRotation();
   left_base_2.resetRotation();
   left_base_3.resetRotation();
   right_base_1.resetRotation();
   right_base_2.resetRotation();
   right_base_3.resetRotation();
  while(Brain.Timer.time(msec)<Time){
    cur=BACKDIS.objectDistance(mm);
    lasterr=err;
    err=Target-cur;
    if(cur/Target>0.9){ //could change this data to control where ki start to affect the motion
      accerr+=err;
    }
    pout=0.3*err;
    iout=0.03*accerr;
    
    if(Target/3>err)
    {
      dout=0.55*(err-lasterr);
      }else{
        dout=0;
        }// kp,kd,ki could be adjusted according to the mass of the robot
    out=pout+iout+dout;
    if(out>Maxspeed){
      out=Maxspeed;
    }
    forward_(0.9*out,out);
   
    wait(20,msec);
  }
  left_base_1.stop();
  left_base_2.stop();
  left_base_3.stop();
  right_base_1.stop();
  right_base_2.stop();
  right_base_3.stop();  
}

void autonomous(void) {
  int count = 0;
  while (true) {
    if (autonomousSelection < 0)
      Brain.Screen.printAt(60, 125, "Auton not selected  ");

    else if (autonomousSelection == 0) {
      Brain.Screen.printAt(60, 125, "Red Autonomous, Flags + Caps Selected");
      Controller1.Screen.print("Inside but not throw");
      Inertial4.calibrate();
      Inertial3.calibrate();
      waitUntil(!Inertial4.isCalibrating()&&!Inertial3.isCalibrating());
      Inertial4.setHeading(0,degrees);
      Inertial3.setHeading(0,degrees);
      throw_(100);
      wait(375,msec);
      throw_(10);
      wait(200,msec);
      forward_(40, 40);
      wait(150,msec);
      ring(-100);
      wait(150,msec);
      ring(0);
      forward_(0, 0);
      GOBACKpid(285, 1500, 80,true);
      basecoast();
      forward_(0,0);
      forward_(70, -70);
      wait(470,msec);
      forward_(0, 0);
      while(Inertial3.angle(deg)+Inertial4.angle(deg)>485){
        forward_(45, -45);
      }
      forward_(0, 0);
      GOpid(480, 1400, 80, 0.5, 0.03, 0.6);
      forward_(0, 0);
      while(Inertial3.angle(deg)+Inertial4.angle(deg)>356){
        forward_(40, -40);
      }
      forward_(0, 0);
      basecoast();
      
      forward_(30,30);
      wait(150,msec);
      forward_(0,0);
      throw_(100);
      wait(500,msec);
      throw_(0);
      throw_(100);
      wait(600,msec);
      throw_(10);
      
      forward_(-20,-20);
      wait(150,msec);
      forward_(0,0);
      ring(100);
      wait(2,sec);
      throw_(100);
      wait(970,msec);
      throw_(0);
      ring(0);
      forward_(-40, -40);
      wait(150,msec);
      forward_(0, 0);
      throw_(100);
      wait(400,msec);
      throw_(0);
      forward_(-40,-40);
      wait(100,msec);
      forward_(0,0);
      while(Inertial3.angle(deg)+Inertial4.angle(deg)<460){
        forward_(-40, 40);
      }
      throw_(100);
      wait(370,msec);
      throw_(0);
      ring(92);
      forward_(45, 45);
      wait(1.5, sec);
      forward_(0, 0);
      wait(2, sec);
      ring(0);
      break;
    }

    else if (autonomousSelection == 1) {
      Brain.Screen.printAt(60, 125, "Red Autonomous, Back Park + Caps");
      Controller1.Screen.print("Inside Roller");
      throw_(100);
      wait(470,msec);
      throw_(10);
      wait(200,msec);
      ring(50);
      wait(500,msec);
      ring(0);
      GOdispid(1100,1300, 100);
      basecoast();
      throw_(100);
      forward_(-100, 100);
      wait(160, msec);
      throw_(10);
      while(Inertial3.angle(deg)+Inertial4.angle(deg)<50){
        forward_(-42,42);
      }
      forward_(0, 0);
      wait(100, msec);
      throw_(100);
      wait(600, msec);
      throw_(0);
      wait(100, msec);
      throw_(100);
      wait(400,msec);
      throw_(10);
      ring(100);
      wait(1.3,sec);
      forward_(30,30);
      wait(50,msec);
      forward_(0,0);
      throw_(100);
      wait(350,msec);
      ring(0);
      throw_(10);
      wait(280, msec);
      throw_(100);
      wait(500,msec);
      throw_(10);
      ring(0);
      
      forward_(-45, 45);
      wait(200, msec);
      forward_(60, 60);
      wait(1, msec);
      while(Inertial3.angle(deg)+Inertial4.angle(deg)<150){
        forward_(-50, 50);
      }
      ring(100);
      wait(200,msec);
      GOpid(300, 700, 100, 0.5, 0.03, 0.6);
      while(Inertial3.angle(deg)+Inertial4.angle(deg)>100){
        forward_(45,-45);
      }
      forward_(60, 60);
      wait(270,msec);
      forward_(0, 0);
      wait(100,msec);
      throw_(100);
      wait(270,msec);
      throw_(10);
      basecoast();
      ring(0);
      
      throw_(100);
      wait(600,msec);
      throw_(0);
      forward_(-45, 45);
      wait(150, msec);
      forward_(-45, -45);
      wait(150, msec);
      while(Inertial3.angle(deg)+Inertial4.angle(deg)<218){
        forward_(-60, 60);
      }
      basecoast();
      ring(100);
      GOpid(300, 900, 100, 0.5, 0.03, 0.6);
      while(Inertial3.angle(deg)+Inertial4.angle(deg)>103){
        forward_(60,-60);
      }
      forward_(60, 60);
      wait(200, msec);
      forward_(0, 0);
      throw_(100);
      wait(150, msec);
      basecoast();
      
      
      wait(400,msec);
      ring(0);
      throw_(10);
      wait(300, msec);
      throw_(100);
      wait(550,msec);
      throw_(0);
      while(Inertial3.angle(deg)+Inertial4.angle(deg)<200){
        forward_(-75, 75);
      }
      while(Distance13.objectDistance(mm)>400){
        forward_(100, 100);
      }
      forward_(0, 100);
      wait(200, msec);
      forward_(100, 100);
      wait(650, msec);
      forward_(23, 23);
      ring(-100);
      wait(150, msec);
      ring(0);
      forward_(0, 0);
       /*
       flywheel(81);//
       wait(2500,msec);
       ring(100);
       wait(410,msec);
       ring(0);
       wait(2500,msec);
       flywheel(82.5);
       wait(1000,msec);
       ring(80);//
       wait(3000,msec);
       flywheel(0);
       ring(0);
       wait(1000,msec);
       RIGHTSPINpid(60, 2000, 40, 0.7, 0.03, 0.9);
       wait(200,msec);

       forward_(30, 30);
       wait(350,msec);
       forward_(0,0);
       wait(300,msec);
       ring(55);
       forward_(30, 30);//
       wait(300,msec);
       ring(0);
       forward_(-20,-20);
       wait(200,msec);
       forward_(0,0);
       wait(200,msec);
       */
       /*forward_(30, 30);
       wait(143,msec);
       forward_(0,0);
       Rollingggg(-50);
       forward_(20, 20);
       wait(136,msec);
       Rollingggg(0);
       forward_(-30,-30);
       wait(143,msec);
       forward_(0,0);
       turn(-30,0);
       wait(1286,msec);
       turn(0,0);
       wait(200,msec);
       forward_(-30, -44);
       wait(2357,msec);
       forward_(0,0);
       wait(200,msec);
       turn(60,0);
       wait(550,msec);
       turn(0,0);
       
       
       wait(200,msec);
       forward_(-30,-30);
       wait(350,msec);
       forward_(0,0);
       wait(200,msec);
       
       flywheel(100);
       wait(3000,msec);
       ring(100);
       wait(6000,msec);
       flywheel(0);
       ring(0);*/
      

      break;
    }

    else if (autonomousSelection == 2) {
      Brain.Screen.printAt(60, 125, "Red auton, far, caps + post + platform");
      Controller1.Screen.print("Red auton, ZMB-3");
      /*
      flywheel(55);
       wait(2000, msec);
       ring(100);
       wait(4000,msec);
       flywheel(0);
       ring(0);
       wait(300,msec);
      
      forward_(30, 30);
       wait(1100,msec);
       forward_(0,0);
       wait(400,msec);
       


       RIGHTSPINpid(245, 1500, 40, 0.6, 0.02, 0.9);
       wait(500,msec);

       forward_(30, 30);
       wait(400,msec);
       forward_(0,0);
       ring(55);
       forward_(20, 20);
       wait(300,msec);
       ring(0);
       forward_(-20,-20);
       wait(200,msec);
       forward_(0,0);

       */

      /* hig_intake_air.set(1);
      forward_no_gyro(900,90);
      forward_no_gyro(300,50);
      hig_intake_air.set(0);
      wait(300,msec);
      turn(-50,0);
      wait(1100,msec);
      turn(0,0);
      wait(300,msec);
      low_intake_air.set(0);
      forward_no_gyro(-500,90);
      forward_no_gyro(200,50);
      wait(200,msec);
      low_intake_mod_air.set(1);
      turn(-50,0);
      wait(1100,msec);
      turn(0,0);
      forward_no_gyro(900,90);*/
      break;
    }

    else if (autonomousSelection == 3) {
      Brain.Screen.printAt(60, 125, "Program Skill");
      Controller1.Screen.print("Red auton, Program Skill");
      flywheel(82);//
       wait(2500,msec);
       ring(100);
       wait(430,msec);
       ring(0);
       wait(1500,msec);
       flywheel(84);
       wait(2000,msec);
       ring(90);//
       wait(3000,msec);
       flywheel(0);
       ring(0);
       wait(500,msec);
       forward_(-30,-30);
       wait(300,msec);
       forward_(0,0);
       wait(500,msec);

       turn(40,0);//change maybe
       wait(2100,msec);
       turn(0,0);
       wait(400,msec);

       forward_(30, 30);
       wait(1600,msec);
       forward_(0,0);
       wait(400,msec);

       RIGHTSPINpid(230, 1500, 40, 0.6, 0.02, 0.9);
       wait(500,msec);

      
       forward_(30, 30);
       wait(450,msec);
       forward_(0,0);
       wait(200,msec);
       ring(55);
       forward_(20, 20);
       wait(300,msec);
       ring(0);
       forward_(-20,-20);
       wait(200,msec);
       forward_(0,0);
      /*hig_intake_air.set(1);
      GOpid(1000, 15000, 100, 0.4, 0.05, 0.65);
      hig_intake_air.set(0);
      forward_no_gyro(-300, 100);
      lift(100);
      forward_no_gyro(-600, 100);
      wait(2, sec);
      lift(0);
      
      lift(400);
      wait(1000,msec);
      forward_no_gyro(350,300); 
      low_intake_air.set(0);
      wait(500,msec);
      ring (70);
      wait(1500,msec);
      lift(0);
      ring(0);

      low_intake_air.set(0);
      forward_no_gyro(-350,200); 
      turn(-100,0);
      wait(150,msec);
      turn(0,0);
      forward_no_gyro(900,500);
      forward_no_gyro(400,600);
      forward_no_gyro(900,300);
      
      turn(120,0);
      wait(280,msec);
      turn(0,0);
      forward_no_gyro(-900,1000);
      forward_no_gyro(-900,500);

      turn(150,0);
      wait(180,msec);
      turn(0,0);
      forward_no_gyro(900,500);
      forward_no_gyro(500,600);
      
      turn(-100,0);
      wait(200,msec);
      forward_no_gyro(900,500);
      */
      break;
    }

    else if (autonomousSelection == 4) {
      Brain.Screen.printAt(60, 125, "Blue Autonomous");
      Controller1.Screen.print("Blue Auton, ZMB-1");
      flywheel(88);
      wait(2000,msec);
      ring(80);
      wait(2500,msec);
      flywheel(0);
      ring(0);
      

      break;
    }

    else if (autonomousSelection == 5) {
      Brain.Screen.printAt(60, 125, "Blue Autonomous, Back Park + Caps");
      Controller1.Screen.print("Blue auton, ZMB-2");
      forward_(30, 30);
       wait(200,msec);
       forward_(0,0);
       ring(55);
       forward_(20, 20);
       wait(300,msec);
       ring(0);
       forward_(-20,-20);
       wait(250,msec);
       forward_(0,0);


       RIGHTSPINpid(110, 1500, 40, 0.6, 0.02, 0.9);
       
       wait(300,msec);

       forward_(-70,-70);
       wait(1800,msec);
       forward_(0,0);
       wait(300,msec);
       forward_(-40,-40);
       wait(300,msec);
       forward_(0,0);
       wait(300,msec);

       turn(40,0);
       wait(1700,msec);
       turn(0,0);
  
       wait(200,msec);

       flywheel(73);
       wait(2000,msec);
       ring(100);
       wait(350,msec);
       ring(0);
       wait(1000,msec);
       ring(100);
       wait(600,msec);
       ring(0);
       flywheel(0);

       wait(300,msec);
       
       RIGHTSPINpid(205, 1500, 40, 0.6, 0.02, 0.9);

       wait(200,msec);

       forward_(-70,-70);
       wait(1100,msec);
       forward_(0,0);
       



      



      break;
    }

    else if (autonomousSelection == 6) {
      Brain.Screen.printAt(60, 125, "Blue auton, far, caps + post + platform");
      Controller1.Screen.print("Blue auton, ZMB-3");
      forward_(30, 30);
       wait(200,msec);
       forward_(0,0);
       ring(55);
       forward_(20, 20);
       wait(300,msec);
       ring(0);
       forward_(-20,-20);
       wait(400,msec);
       forward_(0,0);


       RIGHTSPINpid(210, 1500, 40, 0.6, 0.02, 0.9);
       
       wait(500,msec);
       flywheel(60);
       wait(1500, msec);
       ring(100);
       wait(2000,msec);
       flywheel(0);
       ring(0);

       forward_(-30,-30);
       wait(1700,msec);
       forward_(0,0);
       wait(300,msec);


       
       RIGHTSPINpid(210, 2000, 40, 0.6, 0.02, 0.9);
       wait(200,msec);
       ring(100);
       forward_(20,20);
       wait(3200,msec);
       forward_(0,0);
       ring(0);
       wait(700,msec);

       forward_(-30,-30);
       wait(1000,msec);
       forward_(0,0);

       turn(40,0);
       wait(1300,msec);
       turn(0,0);

       forward_(20,20);
       ring(100);
       wait(500,msec);
       ring(0);
       forward_(0,0);

       flywheel(-80);
       ring(-30);
       wait(300,msec);
       flywheel(0);
       ring(0);




       flywheel(55);
       wait(1000,msec);
       ring(100);
       wait(2000,msec);
       ring(0);
       flywheel(0);


      break;
    }

    else if (autonomousSelection == 7) {
      forward_(30, 30);
       wait(200,msec);
       forward_(0,0);
       ring(55);
       forward_(20, 20);
       wait(300,msec);
       ring(0);
       forward_(-20,-20);
       wait(400,msec);
       forward_(0,0);


       RIGHTSPINpid(210, 1500, 40, 0.6, 0.02, 0.9);
       
       wait(500,msec);
       flywheel(60);
       wait(2000, msec);
       ring(100);
       wait(2000,msec);
       flywheel(0);
       ring(0);

       forward_(-30,-30);
       wait(1700,msec);
       forward_(0,0);
       wait(300,msec);


       
       RIGHTSPINpid(210, 2000, 40, 0.6, 0.02, 0.9);
       wait(200,msec);
       ring(100);
       forward_(20,20);
       wait(3200,msec);
       forward_(0,0);
       ring(0);
       wait(700,msec);


    }

    else {
      Brain.Screen.printAt(60, 125, "Auton %d Running %5d", autonomousSelection,
                           count++);
      vex::task::sleep(100);

      break;
    }
  }
}

void usercontrol(void) {

  int base_air_mod = 0;
  int base_air_save = 1;

  int hig_air_mod = 1;//
  int hig_air_save = 0;//

  int low_air_mod = 0;
  int low_air_save = 1;
  int low_mod_air_mod = 1;//
  int low_mod_air_save = 0;//

  int flywheel_save = 1;
  int flywheel_mod = 0;

  int intake_save = 1;
  int intake_mod = 0;

  int lift_hold = 0;
  while (1) {
    Brain.Screen.printAt(20, 20, "lift = %f", lift_mtr.rotation(deg));

    move(Controller1.Axis3.value(), Controller1.Axis1.value()^5/100000000);///////////change
    if (Controller1.ButtonUp.pressing()) {
      abc=0;
      if (base_air_save) {
        if (base_air_mod) {
          base_air_mod = 0;
        } else {
          base_air_mod = 1;
        }
        base_air_save = 0;
      }
    }
    else{
      base_air_save=1;
    }
    if (base_air_mod == 1) {
      base_air.set(1);
    } else {
      base_air.set(0);
    }
    /*if (Controller1.ButtonA.pressing()) {
base_air.set(0);
lift(100);
forward_(37,37);
wait(1450,msec);
forward_(0,0);

base_air.set(1);
wait(500,msec);
ring(100);
lift(0);

forward_(-50,-50);
wait(420,msec);
forward_(0,0);

turn(50,0);
wait(1010,msec);
turn(0,0);*/
/*
forward_(-40,-40);
wait(2300,msec);
forward_(0,0);

forward_(50,50);
wait(1000,msec);
forward_(0,0);
*/
/*wait(200,msec);
base_air.set(0);
ring(0);*/
/*
turn(-100,0);
wait(100,msec);
turn(0,0);

forward_(-100,-100);
wait(1300,msec);
forward_(0,0);
base_air.set(1);

turn(100,0);
  wait(300,msec);
  turn(0,0);

  forward_(88,100);
wait(1700,msec);
forward_(0,0);

turn(-100,0);
  wait(230,msec);
  turn(0,0);

  forward_(-88,-100);
wait(1500,msec);
forward_(0,0);


turn(100,0);
wait(400,msec);
turn(0,0);

base_air.set(0);
wait(800,msec);

forward_(88,100);
wait(1000,msec);
forward_(0,0);
base_air.set(1);
turn(-100,0);
wait(100,msec);
ring(100);

forward_(-88,-100);
wait(1000,msec);

forward_(-44,-50);
wait(1500,msec);
forward_(0,0);
ring(0);

base_air.set(0);
*/
    //}
    if (Controller1.ButtonDown.pressing()) {
      abc=1;
      /*if (low_air_save) {
        if (low_air_mod) {
          low_air_mod = 0;
        } else {
          low_air_mod = 1;
        }
        low_air_save = 0;
      }
    } else {
      low_air_save = 1;
    }*/
    }
    if (Controller1.ButtonR1.pressing()) {
      if (hig_air_save) {
        if (hig_air_mod) {
          hig_air_mod = 0;
        } else {
          hig_air_mod = 1;
        }
        hig_air_save = 0;
      }
    } else {
      hig_air_save = 1;
    }
    if (hig_air_mod == 0) {
      hig_intake_air.set(0);
    } else {
      hig_intake_air.set(1);
    }
    if (Controller1.ButtonR2.pressing()) {
      if (low_mod_air_save) {
        if (low_mod_air_mod) {
          low_mod_air_mod = 0;
        } else {
          low_mod_air_mod = 1;
        }
        low_mod_air_save = 0;
      }
    } else {
      low_mod_air_save = 1;
    }
    if (low_air_mod == 0) {
      low_intake_air.set(0);
    } else if (low_air_mod == 1) {
      low_intake_air.set(1);
    }
    if (low_mod_air_mod == 0) {
      low_intake_mod_air.set(0);
    } else {
      low_intake_mod_air.set(1);
    }
    
    /*if(Controller1.ButtonR1.pressing()){
      rroll(100);
    }else if(Controller1.ButtonR2.pressing()){
      rroll(-100);
    }else{
      rroll(0);
    }*/

    
    if(Controller1.ButtonRight.pressing()){
      abc=2;
    }
    if(Controller1.ButtonLeft.pressing()){
      /*ring(100);
      wait(250,msec);
      ring(0);
      wait(700,msec);
      flywheel(80);
      wait(500,msec);
      ring(100);
      flywheel(70);
      ring(0);
      wait(1200,msec);
      ring(100);
      wait(750,msec);*/
      abc=3;
      
    }
    
    if (Controller1.ButtonY.pressing()) {
      if (intake_save) {
        if (intake_mod) {
          intake_mod = 0;
        } else {
          intake_mod = 1;
        }
        intake_save = 0;
      }
    } else {
      intake_save = 1;
    }
    if (Controller1.ButtonB.pressing()) {
      ring(-100);
      intake_mod = 0;
    } else if (intake_mod) {
       if(ringC==0){ring(100);}
       else{ring(80);}
    } else {
      ring(0);
    }
   if(deepdarkfantasy.pressing()&&Controller1.ButtonL2.pressing()){
     throwmode=0;
   }else if (deepdarkfantasy.pressing()&&!Controller1.ButtonL2.pressing()) {
    throwmode=1;
   }else if (!deepdarkfantasy.pressing()) {
   throwmode=2;
   }
   if(throwmode==0){
     throw_(100);
     wait(150,msec);
      throwmode=2;
   }
   if(throwmode==1){
     flywheel(10);
     flywheel2.setStopping(hold);
   }
   if(throwmode==2){
     throw_(100);
   }


      
  if(Controller1.ButtonUp.pressing()&&Controller1.ButtonRight.pressing()){
  developing(100);
  wait(2000,msec);
  developing(0);
  }
    wait(20, msec);
  }
}//这程序里还有你写的弧线pid呢

//
// Main will set up the competition functions and callbacks.
//
int main() {
  // Set up callbacks for autonomous and driver control periods.
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);
Controller1.Screen.print(Inertial3.angle());

  // Run the pre-autonomous function.
  pre_auton();
  Brain.Screen.pressed(userTouchCallbackPressed);
  Brain.Screen.released(userTouchCallbackReleased);
  Brain.Screen.setFillColor(vex::color(0x400000));
  Brain.Screen.setPenColor(vex::color(0x400000));
  Brain.Screen.drawRectangle(0, 0, 480, 120);
  Brain.Screen.setFillColor(vex::color(0x000040));
  Brain.Screen.setPenColor(vex::color(0x000040));
  Brain.Screen.drawRectangle(0, 120, 480, 120);

  // initial display
  displayButtonControls(0, false);

  // Prevent main from exiting with an infinite loop.
  while (true) {
    wait(100, msec);

}
}
