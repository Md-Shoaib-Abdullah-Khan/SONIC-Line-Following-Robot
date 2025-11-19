// Left Motor - A in Motor Driver
const int left_enable = 5;
const int left_input_a = 6;
const int left_input_b = 7;

// Right Motor - B in Motor Driver
const int right_enable = 2;
const int right_input_a = 4;
const int right_input_b = 3;

// IR pins and range
const int range = 500;
int ir_pins[8] = {A0,A1,A2,A3,A4,A5,A6,A7};
int ir_sensor_value[8]={0, 0, 0, 0, 0, 0, 0, 0};    

// PID Properties
const double KP = 0.034;
const double KD = 0;
;
double lastError = 0;
const int GOAL = 3500;
const unsigned char MAX_SPEED = 70;

void setup() {
  Serial.begin(9600); //Enable Serial Communications

  // Configure IR Pins
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  pinMode(A2, INPUT);
  pinMode(A3, INPUT);
  pinMode(A4, INPUT);
  pinMode(A5, INPUT);
  pinMode(A6, INPUT);
  pinMode(A7, INPUT);
  
  // Left Motor
  pinMode(left_enable, OUTPUT);
  pinMode(left_input_a, OUTPUT);
  pinMode(left_input_b, OUTPUT);

  // Right Motor
  pinMode(right_enable, OUTPUT);
  pinMode(right_input_a, OUTPUT);
  pinMode(right_input_b, OUTPUT);
}

void loop() {

  // Get line position
  unsigned int current_position = get_current_position();

  int adjustment = calculate_pid(current_position);

  // Display IR
  display_IR_Values(current_position, adjustment);


  // Adjust motors 
  adjust_motor_speed(adjustment);

   //Control direction
  if(adjustment < 0)move_right();  
  else if(adjustment > 0)move_left();
  else move_forward();

}

void read_ir(){
  for(int i = 0; i<8; i++){
  if(analogRead(ir_pins[i]) > range) ir_sensor_value[i]=1;
  else ir_sensor_value[i]=0;
  }
}

int get_current_position(){
  read_ir();
  int current_position = 0;
  int pins = 0;
  for(int i = 0; i<8;i++){
    if(ir_sensor_value[i]){
      current_position += (i*1000);
      pins++;
    }
  }
  if(pins>0) current_position /= pins;
  return current_position;
}

int calculate_pid(int current_position){

  // Compute error from line
  int error = GOAL - current_position;

if(current_position == 0) error =0;
  // Compute motor adjustment
  int adjustment = KP*error + KD*(error - lastError);

  // Store error for next increment
  lastError = error;

  return adjustment;
}

void adjust_motor_speed(int adjustment){
  // calculate speed
  int left_motor_speed = constrain(MAX_SPEED - adjustment, 0, MAX_SPEED); 
  int right_motor_speed = constrain(MAX_SPEED + adjustment, 0, MAX_SPEED);

  // controll speed
  analogWrite(left_enable, left_motor_speed);   //Left Motor Speed
  analogWrite(right_enable, right_motor_speed);  //Right Motor Speed
}

void display_IR_Values(int current_position, int adjustment){

  Serial.print("\n=========IR Values=========\n");

  for(int i = 0; i<8; i++){
    Serial.print(i);
    Serial.print(": ");
    Serial.print(ir_sensor_value[i]);
    Serial.print("\n");
  }
  Serial.print("\nCurrent Position: ");
  Serial.print(current_position);
  Serial.print("\nAdjustment: ");
  Serial.print(adjustment);
  Serial.print("\n");
  //delay(1000);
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
