/*
 * ATtiny85 Laser Trigger System with Gunshot Sound
 * 
 * Uses pin change interrupt for ultra-low power consumption.
 * Wakes from deep sleep when trigger pin is pulled low.
 * Plays gunshot sound when fired.
 */

#include <avr/sleep.h>
#include <avr/power.h>
#include <avr/interrupt.h>

const int laserPin = 0;         // PB0 (Physical pin 5)
const int triggerPin = 1;       // PB1 (Physical pin 6)
const int speakerPin = 3;       // PB3 (Physical pin 2)
const int pulseDuration = 200;  // Laser pulse duration in MICROSECONDS

volatile bool triggerPressed = false;

void setup() {
  // Configure laser pin as output
  pinMode(laserPin, OUTPUT);
  digitalWrite(laserPin, LOW);  // Ensure laser starts OFF
  
  // Configure speaker pin as output
  pinMode(speakerPin, OUTPUT);
  digitalWrite(speakerPin, LOW);
  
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

void playGunshotSound() {
  // Generate a gunshot-like sound using different frequencies and durations
  // Sharp crack sound (high frequency, very short)
  tone(speakerPin, 2000, 5);  // 2kHz for 5ms
  delay(5);
  
  // Pop/explosion (lower frequency, short)
  tone(speakerPin, 800, 20);  // 800Hz for 20ms
  delay(20);
  
  // Rumble/echo (low frequency, longer)
  tone(speakerPin, 200, 50);  // 200Hz for 50ms
  delay(50);
  
  // Final decay
  tone(speakerPin, 100, 30);  // 100Hz for 30ms
  delay(30);
  
  // Ensure speaker is off
  digitalWrite(speakerPin, LOW);
}

void loop() {
  if (triggerPressed) {
    triggerPressed = false;  // Reset flag
    
    // Fire the laser first (quick flash)
    digitalWrite(laserPin, HIGH);
    delayMicroseconds(pulseDuration); // 200 microseconds flash
    digitalWrite(laserPin, LOW);
    
    // Small delay for realism, then play gunshot sound
    delay(10);  // Brief pause between flash and sound
    playGunshotSound();  // Sound plays after laser flash
    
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

// Simple tone function for ATtiny85
void tone(int pin, int frequency, int duration) {
  long period = 1000000L / frequency;
  long half_period = period / 2;
  long cycles = ((long)frequency * duration) / 1000;
  
  for (long i = 0; i < cycles; i++) {
    digitalWrite(pin, HIGH);
    delayMicroseconds(half_period);
    digitalWrite(pin, LOW);
    delayMicroseconds(half_period);
  }
}