/*
 * ATtiny85 Laser Trigger System - Low Power Interrupt Version with Sound
 * 
 * Uses pin change interrupt for ultra-low power consumption.
 * Wakes from deep sleep when trigger pin is pulled low.
 */

#include <avr/sleep.h>
#include <avr/power.h>
#include <avr/interrupt.h>

const int laserPin = 0;         // PB0 (Physical pin 5)
const int triggerPin = 1;       // PB1 (Physical pin 6)
const int speakerPin = 3;       // PB3 (Physical pin 2) - for gunshot sound
const int pulseDuration = 200;  // Laser pulse duration in MICROSECONDS

// ===== GUNSHOT SOUND PARAMETERS - ADJUST THESE =====
const int startFreq = 1600;     // Starting frequency (Hz) - higher = higher pitch
const int endFreq = 100;        // Ending frequency (Hz) - the "boom"
const int totalDuration = 110;  // Total sound duration (ms)
const int numSteps = 15;         // Number of frequency steps (more = smoother)
// ===================================================

volatile bool triggerPressed = false;

void setup() {
  // Configure laser pin as output
  pinMode(laserPin, OUTPUT);
  digitalWrite(laserPin, LOW);
  
  // Configure speaker pin as output
  pinMode(speakerPin, OUTPUT);
  digitalWrite(speakerPin, LOW);
  
  // Configure trigger pin as input with internal pull-up
  pinMode(triggerPin, INPUT_PULLUP);
  
  // Setup pin change interrupt for PB1
  GIMSK |= (1 << PCIE);
  PCMSK |= (1 << PCINT1);
  sei();
  
  // Disable unnecessary peripherals
  power_adc_disable();
  power_usi_disable();
  power_timer1_disable();
  
  delay(100);
}

void playGunshotSound() {
  int stepDuration = totalDuration / numSteps;
  int freqStep = (startFreq - endFreq) / numSteps;
  
  for (int i = 0; i < numSteps; i++) {
    int freq = startFreq - (i * freqStep);
    int period = 1000000 / freq;  // Period in microseconds
    int halfPeriod = period / 2;
    
    unsigned long stepStart = millis();
    while (millis() - stepStart < stepDuration) {
      digitalWrite(speakerPin, HIGH);
      delayMicroseconds(halfPeriod);
      digitalWrite(speakerPin, LOW);
      delayMicroseconds(halfPeriod);
    }
  }
  
  digitalWrite(speakerPin, LOW);  // Ensure speaker is off
}

void loop() {
  if (triggerPressed) {
    triggerPressed = false;
    
    // Fire the laser
    digitalWrite(laserPin, HIGH);
    delayMicroseconds(pulseDuration);
    digitalWrite(laserPin, LOW);
    
    // Play gunshot sound
    playGunshotSound();
    
    // Wait for trigger release
    while (digitalRead(triggerPin) == LOW) {
      delay(10);
    }
    delay(50); // Debounce
  }
  
  // Go to deep sleep
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
  sleep_enable();
  sleep_cpu();
  sleep_disable();
}

ISR(PCINT0_vect) {
  if (digitalRead(triggerPin) == LOW) {
    triggerPressed = true;
  }
}