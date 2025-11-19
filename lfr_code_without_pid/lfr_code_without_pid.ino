// IR Color Range for Analog
const int lowerRange = 450;
const int higherRange = 600;


// Motor Speed
const int fullSpeed = 255;
const int highSpeed = 50;
const int lowSpeed = 70;

// Left Motor - A in Motor Driver
const int left_enable = 11;
const int left_input_a = 13;
const int left_input_b = 12;

// Right Motor - B in Motor Driver
const int right_enable = 10;
const int right_input_a = 9;
const int right_input_b = 8;

// IR Sensor
int ir_pins[4] = {A0,A1,A2,A3};
int ir_values[4];

// Ultrasonic Sensor
int sonar_trig_pins[3] = {2,4,6};
int sonar_echo_pins[3] = {3,5,7};
int sonar_values[3];

    
void setup() {
  // Left Motor
  pinMode(left_enable, OUTPUT);
  pinMode(left_input_a, OUTPUT);
  pinMode(left_input_b, OUTPUT);

  // Right Motor
  pinMode(right_enable, OUTPUT);
  pinMode(right_input_a, OUTPUT);
  pinMode(right_input_b, OUTPUT);

  for(int i = 0; i<4; i++){
    pinMode(ir_pins[i], INPUT);
  }

  for(int i = 0; i<3; i++){
    pinMode(sonar_trig_pins[i], OUTPUT);
  }

  for(int i = 0; i<3; i++){
    pinMode(sonar_echo_pins[i], INPUT);
  }

  Serial.begin(9600);
}

void loop() {
  // Read All IR Values
  readIR();

  // Print the IR Value is Serial Monitor
  for(int i = 0; i<4; i++){
    Serial.print("IR ");
    Serial.print(i);
    Serial.print(": ");
    Serial.println(ir_values[i]);
  }
  Serial.println("\n");

  // Read All Sonar Values
  readSonar();

  // Uses Conditions : Digital Read IR
//  if(ir_values[0] == LOW && ir_values[1] == LOW && ir_values[2] == LOW && ir_values[3] == LOW){
//    moveForward();
//  }
//  else if(ir_values[0] == LOW && ir_values[1] == LOW && ir_values[2] == LOW && ir_values[3] == LOW){
//    moveStop();
//  }
//  else if(ir_values[0] == LOW && ir_values[1] == HIGH && ir_values[2] == HIGH && ir_values[3] == LOW){
//    moveForward();
//  }
//  else if(ir_values[0] == HIGH){
//    moveLeft(); 
//  }
//  else if(ir_values[3] == HIGH){
//    moveRight();
//  }

   // Uses Conditions : Analog Read IR
  if(ir_values[0] < lowerRange && ir_values[1] < lowerRange && ir_values[2] < lowerRange && ir_values[3] < lowerRange){
    moveForward();
  }
  else if(ir_values[0] > higherRange){
    moveLeft(); 
  }
  else if(ir_values[3] > higherRange){
    moveRight();
  }
  else if(ir_values[1] > higherRange || ir_values[2] > higherRange){
    moveForward();
  }
  else if(ir_values[0] > higherRange && ir_values[1] > higherRange && ir_values[2] > higherRange && ir_values[3] > higherRange){
    moveStop();
  }



}


void moveForward(){
  // Left Motor
  analogWrite(left_enable,highSpeed);
  digitalWrite(left_input_a, LOW);
  digitalWrite(left_input_b, HIGH);

  // Right Motor
  analogWrite(right_enable,highSpeed);
  digitalWrite(right_input_a, HIGH);
  digitalWrite(right_input_b, LOW);
}

void moveBackward(){
  // Left Motor
  analogWrite(left_enable,highSpeed);
  digitalWrite(left_input_a, HIGH);
  digitalWrite(left_input_b, LOW);

  // Right Motor
  analogWrite(right_enable,highSpeed);
  digitalWrite(right_input_a, LOW);
  digitalWrite(right_input_b, HIGH);
}

void moveStop(){
  // Left Motor
  digitalWrite(left_input_a, LOW);
  digitalWrite(left_input_b, LOW);

  // Right Motor
  digitalWrite(right_input_a, LOW);
  digitalWrite(right_input_b, LOW);
  exit(0);
}

void moveLeft(){
  
  // Left Motor
  analogWrite(left_enable,lowSpeed);
  digitalWrite(left_input_a, HIGH);
  digitalWrite(left_input_b, LOW);

  // Right Motor
  analogWrite(right_enable,lowSpeed);
  digitalWrite(right_input_a, HIGH);
  digitalWrite(right_input_b, LOW);
}


void moveRight(){

  moveBackward();
  
  // Left Motor
  analogWrite(left_enable,lowSpeed);
  digitalWrite(left_input_a, LOW);
  digitalWrite(left_input_b, HIGH);

  // Right Motor
  analogWrite(right_enable,lowSpeed);
  digitalWrite(right_input_a, LOW);
  digitalWrite(right_input_b, HIGH);
}

void readIR(){
  for(int i = 0; i<4; i++){
//    ir_values[i] = digitalRead(ir_pins[i]);
    ir_values[i] = analogRead(ir_pins[i]);
  }
}

void readSonar(){
  for(int i = 0; i<3; i++){
    digitalWrite(sonar_trig_pins[i],LOW);
    delayMicroseconds(2);
    digitalWrite(sonar_trig_pins[i],HIGH);
    delayMicroseconds(10);
    digitalWrite(sonar_trig_pins[i],LOW);
    long duration = pulseIn(sonar_echo_pins[i], HIGH);
    int distance = ((duration*34000)/1000000.0)/2.0;  // Speeds of sound is 340 m/s
    sonar_values[i] = distance;
  }
}
