/*
 * ATtiny85 Laser Trigger System - Low Power Interrupt Version
 * 
 * Uses pin change interrupt for ultra-low power consumption.
 * Wakes from deep sleep when trigger pin is pulled low.
 */

#include <avr/sleep.h>
#include <avr/power.h>
#include <avr/interrupt.h>

const int laserPin = 0;         // PB0 (Physical pin 5)
const int triggerPin = 1;       // PB1 (Physical pin 6)
const int pulseDuration = 200;  // Laser pulse duration in MICROSECONDS (1000 = 1ms)

volatile bool triggerPressed = false;

void setup() {
  // Configure laser pin as output
  pinMode(laserPin, OUTPUT);
  digitalWrite(laserPin, LOW);  // Ensure laser starts OFF
  
  // Configure trigger pin as input with internal pull-up
  pinMode(triggerPin, INPUT_PULLUP);
  
  // Setup pin change interrupt for PB1 (trigger pin)
  GIMSK |= (1 << PCIE);    // Enable pin change interrupts
  PCMSK |= (1 << PCINT1);  // Enable interrupt on PB1
  sei();                   // Enable global interrupts
  
  // Disable unnecessary peripherals to save power
  power_adc_disable();      // Disable ADC
  power_usi_disable();      // Disable USI
  power_timer1_disable();   // Disable Timer 1
  
  delay(100);
}

void loop() {
  if (triggerPressed) {
    triggerPressed = false;  // Reset flag
    
    // Fire the laser
    digitalWrite(laserPin, HIGH);
    delayMicroseconds(pulseDuration); //use microseconds
    digitalWrite(laserPin, LOW);
    
    // Wait for trigger release
    while (digitalRead(triggerPin) == LOW) {
      delay(10);
    }
    delay(50); // Debounce
  }
  
  // Go to deep sleep to save battery
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
  sleep_enable();
  sleep_cpu();
  sleep_disable();
}

// Pin change interrupt service routine
ISR(PCINT0_vect) {
  // Only set flag if trigger pin is actually low
  if (digitalRead(triggerPin) == LOW) {
    triggerPressed = true;
  }
}