#include <Servo.h>

const int NUM_MOTORS = 6;
Servo servos[NUM_MOTORS];

// PWM Pin Mapping:
// [0]=Thumb, [1]=Index, [2]=Middle, [3]=Ring, [4]=Pinky, [5]=Wrist
const int SERVO_PINS[NUM_MOTORS] = {3, 5, 6, 9, 10, 11};

// Safe mechanical angle limits (adjust after tying tendons to 3D-printed parts)
int minAngle[NUM_MOTORS] = {15, 15, 15, 15, 15, 20};
int maxAngle[NUM_MOTORS] = {165, 165, 165, 165, 165, 160};

// Neutral startup pose: all 5 fingers open (165°), wrist centered (90°)
const int START_POSE[NUM_MOTORS] = {165, 165, 165, 165, 165, 90};

char inputBuffer[48];
byte bufferIndex = 0;

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < NUM_MOTORS; i++) {
    servos[i].attach(SERVO_PINS[i]);
    servos[i].write(START_POSE[i]);
  }
}

void loop() {
  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '\n') {
      inputBuffer[bufferIndex] = '\0';
      parseAndMove(inputBuffer);
      bufferIndex = 0;
    } else if (bufferIndex < sizeof(inputBuffer) - 1) {
      inputBuffer[bufferIndex++] = c;
    }
  }
}

void parseAndMove(char* data) {
  int values[NUM_MOTORS];
  int count = 0;
  char* token = strtok(data, ",");

  while (token != NULL && count < NUM_MOTORS) {
    values[count++] = atoi(token);
    token = strtok(NULL, ",");
  }

  if (count == NUM_MOTORS) {
    for (int i = 0; i < NUM_MOTORS; i++) {
      int safeDeg = constrain(values[i], minAngle[i], maxAngle[i]);
      servos[i].write(safeDeg);
    }
  }
}
