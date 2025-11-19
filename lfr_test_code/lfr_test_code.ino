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

  // Serial Monitor
  Serial.begin(9600);
}

void loop() {
  // Read All IR Values
  //readIR();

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

  // Print the Sonar Value is Serial Monitor
  for(int i = 0; i<3; i++){
    Serial.print("Sonar ");
    Serial.print(i);
    Serial.print(": ");
    Serial.println(sonar_values[i]);
  }
  Serial.println("\n");

  delay(2000);



  // Basic Function
  moveForward();
//  moveBackward();
//  moveStop();
//  moveLeft();
//  moveRight();

//  moveForward();
//  delay(2000);
//  moveStop();
//  moveLeft();
//  delay(2000);
//  moveStop();
//  moveBackward();
//  delay(2000);
//  moveStop();
//  moveRight();
//  delay(2000);
//  moveStop();
//  moveBackward();
//  moveStop();
//  delay(10000);

//moveLeft();
}


void moveForward(){
  // Left Motor
  analogWrite(left_enable,255);
  digitalWrite(left_input_a, LOW);
  digitalWrite(left_input_b, HIGH);

  // Right Motor
  analogWrite(right_enable,255);
  digitalWrite(right_input_a, HIGH);
  digitalWrite(right_input_b, LOW);
}

void moveBackward(){
  // Left Motor
  analogWrite(left_enable,255);
  digitalWrite(left_input_a, HIGH);
  digitalWrite(left_input_b, LOW);

  // Right Motor
  analogWrite(right_enable,255);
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
}

void moveLeft(){
  // Left Motor
  analogWrite(left_enable,255);
  digitalWrite(left_input_a, LOW);
  digitalWrite(left_input_b, LOW);

  // Right Motor
  analogWrite(right_enable,255);
  digitalWrite(right_input_a, HIGH);
  digitalWrite(right_input_b, LOW);
}


void moveRight(){
  // Left Motor
  analogWrite(left_enable,255);
  digitalWrite(left_input_a, LOW);
  digitalWrite(left_input_b, HIGH);

  // Right Motor
  analogWrite(right_enable,255);
  digitalWrite(right_input_a, LOW);
  digitalWrite(right_input_b, LOW);
}

void readIR(){
  for(int i = 0; i<4; i++){
    ir_values[i] = digitalRead(ir_pins[i]);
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
