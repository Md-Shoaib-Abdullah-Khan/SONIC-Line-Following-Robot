const int range = 500;
// Left Motor - A in Motor Driver
const int left_enable = 5;
const int left_input_a = 6;
const int left_input_b = 7;

// Right Motor - B in Motor Driver
const int right_enable = 2;
const int right_input_a = 4;
const int right_input_b = 3;

//PID 
float Kp=5,Ki=0,Kd=0.5;//change the value of kp ,ki and kd factors randomly and find a set of these value wich works good for your robot 
float error=0,saved_error=0, P=0, I=0, D=0, PID_value=0;//defining the intial value 0
float previous_error=0, previous_I=0;//defining initially values of previous_error and previous_I 0 
bool surface = false;
int stop_timer=0;

//IR sensor
int sensor[8]={0, 0, 0, 0, 0, 0, 0, 0};//defining the sensor arrey of 5 
int initial_motor_speed=100;//defining the initial value of the motor speed as 100,can be changed
String sensor_value="00000000";

//Backup ir sensor
int backup_sensor[2]={0,0};

//Trackout
bool trackout = false;

// Ultrasonic Sensor
int sonar_trig_pins[3] = {A10,A12,A14};
int sonar_echo_pins[3] = {A11,A13,A15};
int sonar_values[3] = {0,0,0};

//led board
int led_pins[14] = {26,28,30,32,34,36,38,40,42,44,46,48,50,52};

//Cave
bool cave=false;
int left_distance =100, right_distance =100, front_distance=100;

//Obstacle
int rotation_delay = 800;
int movement_delay = 1000;

//Functions
void read_ir_values(void);//function that reads sensor values
void error_calculationvoid();
void calculate_pid(void);//function that caluculates the pid value
void motor_control(void);//function that perform motor control action
void general_cases_errors();
String sensor_value_calculation();
void move_left();
void move_right();
void move_forward();
void move_stop();
void avoid_obstacle();

void setup()
{
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  pinMode(A2, INPUT);
  pinMode(A3, INPUT);
  pinMode(A4, INPUT);
  pinMode(A5, INPUT);
  pinMode(A6, INPUT);
  pinMode(A7, INPUT);

  //Backup_ir
  pinMode(A8, INPUT);
  pinMode(A9, INPUT);

 // Left Motor
  pinMode(left_enable, OUTPUT);
  pinMode(left_input_a, OUTPUT);
  pinMode(left_input_b, OUTPUT);

  // Right Motor
  pinMode(right_enable, OUTPUT);
  pinMode(right_input_a, OUTPUT);
  pinMode(right_input_b, OUTPUT);

  // UV Sensor
  for(int i = 0; i<3; i++){
    pinMode(sonar_trig_pins[i], OUTPUT);
  }

  for(int i = 0; i<3; i++){
    pinMode(sonar_echo_pins[i], INPUT);
  }

  for(int i = 0; i<14; i++){
    pinMode(led_pins[i], OUTPUT);
  }
  Serial.begin(9600);
  
}

void loop()
{
     readSonar(); //sonar values are read 
    if(left_distance <30 && right_distance <30 && left_distance && right_distance )  //condition for cave
  {
    if(left_distance <10) error = 10 - left_distance;
    else if(right_distance < 10) error = right_distance - 10;
    else error = 0; 
  }
  else if(front_distance < 10 && front_distance){
    avoid_obstacle();
    error=0;
  }
   else{
    read_ir_values();//sensor data is read
     error_calculation();
}
    calculate_pid();// pid is calculated
    motor_control();//motor speed is controlled
    led_board();
}

void read_ir_values()
{
  if(analogRead(A0) > range) sensor[0]=1;
 else sensor[0]=0;
 if(analogRead(A1) > range) sensor[1]=1;
 else sensor[1]=0;
 if(analogRead(A2) > range) sensor[2]=1;
 else sensor[2]=0;
 if(analogRead(A3) > range) sensor[3]=1;
 else sensor[3]=0;
 if(analogRead(A4) > range) sensor[4]=1;
 else sensor[4]=0;
 if(analogRead(A5) > range) sensor[5]=1;
 else sensor[5]=0;
 if(analogRead(A6) > range) sensor[6]=1;
 else sensor[6]=0;
 if(analogRead(A7) > range) sensor[7]=1;
 else sensor[7]=0;
 if(analogRead(A8) > range) backup_sensor[0]=1;
 else backup_sensor[0]=0;
 if(analogRead(A9) > range) backup_sensor[1]=1;
 else backup_sensor[1]=0;
 
//
//Serial.print("1: ");
//  Serial.print(analogRead(A0));
//  Serial.print(" ");
//  Serial.print("2: ");
//  Serial.print(analogRead(A1));
//  Serial.print(" ");
//  Serial.print("3: ");
//  Serial.print(analogRead(A2));
//  Serial.print(" ");
//  Serial.print("4: ");
//  Serial.print(analogRead(A3));
//  Serial.print(" ");
//  Serial.print("5: ");
//  Serial.print(analogRead(A4));
//  Serial.print(" ");
//  Serial.print("6: ");
//  Serial.print(analogRead(A5));
//  Serial.print(" ");
//  Serial.print("7: ");
//  Serial.print(analogRead(A6));
//  Serial.print(" ");
//  Serial.print("8: ");
//  Serial.print(analogRead(A7));
//  Serial.print(" ");
//  Serial.println();
Serial.print("1: ");
  Serial.print(analogRead(A0));
  Serial.print(" ");
  Serial.print("2: ");
  Serial.print(analogRead(A1));
  Serial.print(" ");
  Serial.print("3: ");
  Serial.print(analogRead(A2));
  Serial.print(" ");
  Serial.print("4: ");
  Serial.print(analogRead(A3));
  Serial.print(" ");
  Serial.print("5: ");
  Serial.print(analogRead(A4));
  Serial.print(" ");
  Serial.print("6: ");
  Serial.print(analogRead(A5));
  Serial.print(" ");
  Serial.print("7: ");
  Serial.print(analogRead(A6));
  Serial.print(" ");
  Serial.print("8: ");
  Serial.print(analogRead(A7));
  Serial.print(" ");
  Serial.println();

if(backup_sensor[0])digitalWrite(led_pins[0], HIGH);
  else digitalWrite(led_pins[0], LOW);
  if(backup_sensor[1])digitalWrite(led_pins[2], HIGH);
  else digitalWrite(led_pins[2], LOW);
  //delay(500);
}

void led_board(){
  for(int i=0; i<8;i++)
    if(sensor[i])digitalWrite(led_pins[i+3], HIGH);
    else digitalWrite(led_pins[i+3], LOW);
}

String sensor_value_calculation(){
    
    return String(String(sensor[0])+String(sensor[1])+String(sensor[2])+String(sensor[3])+String(sensor[4])+String(sensor[5])+String(sensor[6])+String(sensor[7]));
}

void calculate_pid()//calculating pid 
{
    P = error;
//    I = I + previous_I;
    D = error-previous_error;
    
    PID_value = (Kp*P) + (Ki*I) + (Kd*D);
    
//    previous_I=I;
    previous_error=error;
    //Serial.println(PID_value);
}

void motor_control()//motor control
{
    // Calculating the effective motor speed:
    int left_motor_speed = constrain(initial_motor_speed+PID_value,0,initial_motor_speed); 
    int right_motor_speed = constrain(initial_motor_speed-PID_value,0,initial_motor_speed);
    
  if((int)PID_value > 0){
     right_motor_speed = initial_motor_speed - 30 + PID_value; 
    }
    else if((int)PID_value < 0){
      left_motor_speed = initial_motor_speed - 30 - PID_value;
    }
  analogWrite(left_enable, left_motor_speed);   //Left Motor Speed
    analogWrite(right_enable, right_motor_speed);  //Right Motor Speed

//Serial.print(PID_value);
//Serial.print(" ");
// Serial.print(left_motor_speed);
// Serial.print(" ");
// Serial.println(right_motor_speed);
    
    
    if((int)PID_value > 0) move_right();
    else if((int)PID_value < 0)move_left();
    else move_forward();



//    Serial.print(error);
//    Serial.print(" ");
//    Serial.print(left_motor_speed);
//    Serial.print(" ");
//    Serial.print(right_motor_speed);
//    Serial.print(" ");
    //Serial.println(sensor_value);
    //delay(500);
}

void readSonar(){
  for(int i = 0; i<3; i++){
    digitalWrite(sonar_trig_pins[i],LOW);
    delayMicroseconds(2);
    digitalWrite(sonar_trig_pins[i],HIGH);
    delayMicroseconds(2);
    digitalWrite(sonar_trig_pins[i],LOW);
    float duration = pulseIn(sonar_echo_pins[i], HIGH, 5000);
    
    float distance = (duration*.034)/2.0;  // Speeds of sound is 340 m/s
    sonar_values[i] = distance;

    if(sonar_values[i] < 10 && sonar_values[i])digitalWrite(led_pins[i + 11], HIGH);
    else digitalWrite(led_pins[i + 11], LOW); 
//    Serial.print(i);
//    Serial.print(" : ");
//    Serial.print(distance);
//    Serial.print(" cm ");
  }
  //Serial.println();
  left_distance = sonar_values[0];
  right_distance = sonar_values[2];
  
}

void avoid_obstacle(){

   analogWrite(left_enable, 70);   //Left Motor Speed
   analogWrite(right_enable, 70);  //Right Motor Speed
   move_left();
   delay(780);
   move_forward();
   delay(movement_delay);
   move_right();
  delay(rotation_delay);
  move_forward();
  delay(movement_delay);
  move_right();
  delay(rotation_delay);
  move_forward();
  delay(movement_delay);
  move_left();
  delay(780);
  move_forward();
}


void move_left(){
      
    //Left motor reversed speed
    digitalWrite(left_input_a, HIGH);
    digitalWrite(left_input_b, LOW);

    //Right motor forward speed
    digitalWrite(right_input_a, HIGH);
    digitalWrite(right_input_b, LOW);
}

void move_right(){
   
  // Left Motor forward speed
  digitalWrite(left_input_a, LOW);
  digitalWrite(left_input_b, HIGH);

  // Right Motor reversed speed
  digitalWrite(right_input_a, LOW);
  digitalWrite(right_input_b, HIGH);
 }

void move_forward(){
  
  // Left Motor forward speed
  digitalWrite(left_input_a, LOW);
  digitalWrite(left_input_b, HIGH);

  // Right Motor forward speed
  digitalWrite(right_input_a, HIGH);
  digitalWrite(right_input_b, LOW);
 }

 void move_stop(){
  
  // Left Motor stop
  digitalWrite(left_input_a, LOW);
  digitalWrite(left_input_b, LOW);

  // Right Motor stop
  digitalWrite(right_input_a, LOW);
  digitalWrite(right_input_b, LOW);
  exit(0);
 }

 void error_calculation(){
  
   if(sensor[0] == 0 && sensor[7] == 0&&(sensor[1] ==1 || sensor[2]==1 || sensor[3]==1 || sensor[4]==1 || sensor[5]==1 || sensor[6]==1)) surface = false;
  else if(sensor[0] == 1 && sensor[7] == 1&& (sensor[1]==0 || sensor[2]==0 || sensor[3]==0 || sensor[4]==0 || sensor[5]==0 || sensor[6]==0)) surface = true;
  //Serial.println(surface);
  sensor_value = sensor_value_calculation();
  
if(surface == false){
  
if(sensor_value == "00000000"){
  if(!trackout)error = 0;
  if(backup_sensor[0] == 1 &&backup_sensor[1] == 0){
    error = -5;
    trackout = true;
  }
  else if(backup_sensor[0] == 0 &&backup_sensor[1] == 1){
    error = 5;
    trackout = true;
  }
}
else if(sensor_value == "00001000")error = 1;
else if(sensor_value == "00000100")error = 2;
else if(sensor_value == "00000010")error = 4;
else if(sensor_value == "00000001")error = 5;
else if(sensor_value == "00010000")error = -1;
else if(sensor_value == "00100000")error = -2;
else if(sensor_value == "01000000")error = -4;
else if(sensor_value == "10000000")error = -5;
else if(sensor_value == "00011000")error = 0;
else if(sensor_value == "00011100")error = 1;
else if(sensor_value == "00001100")error = 2;
else if(sensor_value == "00001110")error = 3;
else if(sensor_value == "00000110")error = 4;
else if(sensor_value == "00000111")error = 5;
else if(sensor_value == "00000011")error = 5;
else if(sensor_value == "00111000")error = -1;
else if(sensor_value == "00110000")error = -2;
else if(sensor_value == "01110000")error = -3;
else if(sensor_value == "01100000")error = -4;
else if(sensor_value == "11100000")error = -5;
else if(sensor_value == "11000000")error = -5;
else if(sensor_value == "00001111")error = 5;
else if(sensor_value == "00011110")error = 3;
else if(sensor_value == "01111000")error = -3;
else if(sensor_value == "11110000")error = -5;
else if(sensor_value == "00011111")error = 3;
else if(sensor_value == "00111110")error = 2;
else if(sensor_value == "01111100")error = -2;
else if(sensor_value == "11111000")error = -3;
else if(sensor_value == "00111111")error = 2;
else if(sensor_value == "11111100")error = -2;
else if(sensor_value == "01111111")error = 1;
else if(sensor_value == "11111110")error = -1;
else if(sensor_value == "11111111")error = 0;
else if(sensor_value == "00011001" || sensor_value == "00011101" || sensor_value == "00111001" || sensor_value == "00011011" || sensor_value == "0011011" || sensor_value == "0111011")
error = 5;
//else if((sensor_value == "00001000" || sensor_value == "00010000" || sensor_value == "00011000") && backup_sensor[1])
//{
//  error = 5;
//  trackout = true;
//}
if(sensor_value == "11111111"){
    stop_timer ++;
    if(stop_timer > 250)move_stop();
  }
  else stop_timer = 0;

if(sensor_value != "00000000") trackout = false;

//Serial.println("white");

}
else {

  if(sensor_value == "11111111"){
    stop_timer ++;
    if(stop_timer > 250)move_stop();
  }
  else stop_timer = 0;
  //Serial.println("black");
  //delay(500);
 if(sensor_value == "00000000"){
  error = 0;
}
else if(sensor_value == "11110111")error = 1;
else if(sensor_value == "11111011")error = 2;
else if(sensor_value == "11111101")error = 4;
else if(sensor_value == "11111110")error = 5;
else if(sensor_value == "11101111")error = -1;
else if(sensor_value == "11011111")error = -2;
else if(sensor_value == "10111111")error = -4;
else if(sensor_value == "01111111")error = -5;
else if(sensor_value == "11100111")error = 0;
else if(sensor_value == "11100011")error = 1;
else if(sensor_value == "11110011")error = 2;
else if(sensor_value == "11110001")error = 3;
else if(sensor_value == "11111001")error = 4;
else if(sensor_value == "11111000")error = 5;
else if(sensor_value == "11111100")error = 5;
else if(sensor_value == "11000111")error = -1;
else if(sensor_value == "11001111")error = -2;
else if(sensor_value == "10001111")error = -3;
else if(sensor_value == "10011111")error = -4;
else if(sensor_value == "00011111")error = -5;
else if(sensor_value == "00111111")error = -5;
else if(sensor_value == "11110000")error = 5;
else if(sensor_value == "11100001")error = 3;
else if(sensor_value == "10000111")error = -3;
else if(sensor_value == "00001111")error = -5;
else if(sensor_value == "11100000")error = 3;
else if(sensor_value == "11000001")error = 2;
else if(sensor_value == "10000011")error = -2;
else if(sensor_value == "00000111")error = -3;
else if(sensor_value == "11000000")error = 2;
else if(sensor_value == "00000011")error = -2;
else if(sensor_value == "10000000")error = 1;
else if(sensor_value == "00000001")error = -1;
else if(sensor_value == "11111111"){
  if(!trackout)error = 0;

  if(backup_sensor[0] == 0 &&backup_sensor[1] == 1){
    error = -5;
    trackout = true;
  }
  else if(backup_sensor[0] == 1 &&backup_sensor[1] == 0){
    error = 5;
    trackout = true;
  }
}
   if(sensor_value != "11111111") trackout = false;
}
   
}
