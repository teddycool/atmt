#ifndef Z_MAIN_CONTROL_LOOP_H
#define Z_MAIN_CONTROL_LOOP_H

#include <stdint.h>
#include <math.h>

class Usensor;
class ACCsensor;
class Compass;
class Motor;
class Steer;
class Mqtt;

// Global objects
extern Usensor ultraSound;
extern ACCsensor accelSensor;
extern Compass compass;
extern Motor motor;
extern Steer steer;
extern Mqtt mqtt;

extern char chipId[17];
extern long int age;

// -----------------------------
// Configuration
// -----------------------------
enum class RunMode {
  REAL,     // Minimal serial output for production
  DEBUG     // Full serial output for development
};

struct ControlConfig {
  // Distances in cm
  float frontStopDist = 20.0f;
  float sideMinDist   = 6.0f;

  // Corridor-centering
  float centerDeadband = 3.0f;     // |UR - UL| below this => go straight
  uint8_t steerHoldSamples = 3;    // hysteresis before changing steering

  // PWM
  int pwmExplore = 95;
  int pwmSlow    = 95;
  int pwmReverse = -95;

  // Timing
  uint32_t telemetryPeriodMs = 500;
  uint32_t recoverReverseMs  = 1500;
  uint32_t recoverTurnMs     = 1000;
  uint32_t stuckFrontMs      = 500;

  // Filtering
  float usAlpha = 0.35f;          // exponential smoothing factor
  float imuAlpha = 0.25f;

  // Run mode
  RunMode runMode = RunMode::REAL;  // Set to REAL for production
};

extern ControlConfig cfg;

// -----------------------------
// Basic types
// -----------------------------
enum class Mode {
  IDLE,
  EXPLORE,
  RECOVER,
  STOP
};

enum class SteerCmd {
  LEFT,
  STRAIGHT,
  RIGHT
};

struct RawSensors {
  float ul = NAN;       // ultrasonic left
  float ur = NAN;       // ultrasonic right
  float uf = NAN;       // ultrasonic front
  float ub = NAN;       // ultrasonic back
  float yawRate = NAN;  // deg/s
  float gyX = NAN;      // gyro X
  float gyY = NAN;      // gyro Y
  float gyZ = NAN;      // gyro Z
  float heading = NAN;  // deg
  // Compass values
  float magX = NAN;     // magnetic field X
  float magY = NAN;     // magnetic field Y
  float magZ = NAN;     // magnetic field Z
  float compass = NAN;  // calculated compass heading
  // Accelerometer values
  float accX = NAN;     // acceleration X
  float accY = NAN;     // acceleration Y
  float accZ = NAN;     // acceleration Z
};

struct FilteredSensors {
  float ul = NAN;
  float ur = NAN;
  float uf = NAN;
  float ub = NAN;
  float yawRate = NAN;
  float gyX = NAN;
  float gyY = NAN;
  float gyZ = NAN;
  float heading = NAN;
  // Compass values
  float magX = NAN;
  float magY = NAN;
  float magZ = NAN;
  float compass = NAN;
  // Accelerometer values
  float accX = NAN;
  float accY = NAN;
  float accZ = NAN;
};

struct Features {
  float width = NAN;         // ul + ur
  float centerError = NAN;   // ur - ul
  bool frontBlocked = false;
  bool rearBlocked = false;
  bool narrow = false;
};

struct Command {
  int motorPwm = 0;                  // negative = reverse
  SteerCmd steer = SteerCmd::STRAIGHT;
};

struct TelemetryFrame {
  uint32_t seq = 0;
  uint32_t tMs = 0;
  uint32_t freeHeap = 0;  // bytes
  Mode mode = Mode::IDLE;

  RawSensors raw;
  FilteredSensors filt;
  Features feat;
  Command cmd;
};

// -----------------------------
// Global state
// -----------------------------
extern Mode g_mode;
extern Command g_cmd;

extern RawSensors g_raw;
extern FilteredSensors g_filt;
extern Features g_feat;

extern uint32_t g_seq;
extern uint32_t g_lastTelemetryMs;
extern uint32_t g_lastMqttStatusMs;
extern uint32_t g_frontBlockedSinceMs;
extern uint32_t g_recoverStartMs;

extern SteerCmd g_lastRequestedSteer;
extern SteerCmd g_appliedSteer;
extern uint8_t g_sameSteerCount;

#endif // Z_MAIN_CONTROL_LOOP_H
