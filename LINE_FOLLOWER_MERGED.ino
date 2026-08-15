

#include "motor.h"
#include "serial.h"
#include "adc.h"

const int th = 100; // threshold for line detection

void setup() {
  motor_pin_config();
  timer0_pwm_init();
  usartInit();
  adcInit();
  _delay_ms(1000);
}

void loop() {
  int ls = readAdc(0); // left sensor
  int ms = readAdc(1); // middle sensor
  int rs = readAdc(2); // right sensor

  // T-section: left + middle on the line, right sensor off it
  if ((ls < th) && (ms < th) && (rs > th)) {
    rotate(); // pivot turn instead of a timed forward-turn
  }
  // On line, centered
  else if ((ls < th) && (ms > th) && (rs < th)) {
    fwd(100, 100);
  }
  // Drifted left: correct toward the right
  else if ((ls > th) && (ms < th) && (rs < th)) {
    fwd(60, 100);
  }
  // Drifted right: correct toward the left
  else if ((ls < th) && (ms < th) && (rs < th)) {
    fwd(100, 60);
  }
  // Lost the line entirely: stop
  else if ((ls > th) && (ms > th) && (rs > th)) {
    stop();
  }
}
