//VARIABLES 
//import time?
int flex1 = A0;
int flex2 = A1;
int flex3 = A2;

String dataLabel1 = "Time";
String dataLabel2 = "mV";

//variables for csv
float percent = .05;
int threshold = 1024*percent;

//variables for pnuematics
float potValue = 0; //in mV
float goalValue = 0; //in PSI
float currValue = 0; //in PSI
const int maxPressure = 28;

const int potPin =A0;
const int s1 = 2; //intake
const int s2 = 3; //vacuum

//MPRLS stuff
#include <Wire.h>
#include "Adafruit_MPRLS.h"

// You dont *need* a reset and EOC pin for most uses, so we set to -1 and don't connect
#define RESET_PIN  -1  // set to any GPIO pin # to hard-reset on begin()
#define EOC_PIN    -1  // set to any GPIO pin to read end-of-conversion by pin
Adafruit_MPRLS mpr = Adafruit_MPRLS(RESET_PIN, EOC_PIN);


int data1, data3, data2, curr1, curr3, curr2;


//SET UP
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(flex1, INPUT);
  pinMode(flex2, INPUT);
  pinMode(flex3, INPUT);
  pinMode(s2, OUTPUT);
  pinMode(s1, OUTPUT);
  Serial.println("******Soft Robotic Gripper Control and Sensing********");

  //TESTS WITHIN SET UP!
  Serial.println("MPRLS Simple Test");
  if (! mpr.begin()) {
    Serial.println("Failed to communicate with MPRLS sensor, check wiring?");
    while (1) {
      delay(10);
    }
  }
  Serial.println("Found MPRLS sensor");
}

//MAIN LOOP
void loop() {
  //collect sensor data 
  data1= analogRead(flex1);
  data2= analogRead(flex2);
  data3= analogRead(flex3);

  potValue = analogRead(potPin);
  goalValue = (potValue/1023)*28;
  currValue = mpr.readPressure()/68.947572932;
  float difference = goalValue-currValue;

  //air control
  if (abs(difference)>1){ //change needed
    if(goalValue>currValue){
      intake();
    }
    else if (goalValue<currValue){ //vacuum
      vacuum();
    }
  }
  else{ //nuetral
    nuetral();
  }

  //printing sensor values 
  //run if trying to com with python
  //if((curr2>= data2+threshold || curr2<= data2-threshold)&(curr3>= data3+threshold || curr3<= data3-threshold)&(curr1>= data1+threshold || curr1<= data1-threshold)){
  //Serial print time since started
    Serial.print(data1);
    Serial.print(",");
    Serial.print(data2);
    Serial.print(",");
    Serial.println(data3);
    curr2 = data2;
    curr3=data3;
    curr1=data1;
  //}

  delay(400);
}

//METHODS
void intake(){
  digitalWrite(s1, HIGH);
  digitalWrite(s2, LOW);
  // Serial.print(currValue);
  // Serial.print(", ");
  // Serial.print(goalValue);
  // Serial.print(", ");
  // Serial.print(potValue);
  // Serial.print(", ");
  // Serial.println("Intaking air...");
}

void vacuum(){
  digitalWrite(s1, LOW);
  digitalWrite(s2, HIGH);
  // Serial.print(currValue);
  // Serial.print(", ");
  // Serial.print(goalValue);
  // Serial.print(", ");
  // Serial.print(potValue);
  // Serial.print(", ");
  // Serial.println("Vacuuming air...");
}

void nuetral(){
  digitalWrite(s1, LOW);
  digitalWrite(s2, LOW);
  Serial.print(currValue);
  // Serial.print(", ");
  // Serial.print(goalValue);
  // Serial.print(", ");
  // Serial.print(potValue);
  // Serial.print(", ");
  // Serial.println("At nuetral!!!");
}

