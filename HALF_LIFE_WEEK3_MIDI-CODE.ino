
/*
 * HALF-LIFE WEEK 3
 * Features:
 * - Six capacitive touch pads
 * - Automatic touch calibration
 * - Polyphonic MIDI notes
 * - Rotary encoder modulation
 * - Slide potentiometer volume
 * - Octave adjustment
 * - Four instrument modes
  */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MCP23X17.h>
#include "sdkconfig.h"

// USB MIDI CONFIGURATION

#if ARDUINO_USB_MODE
  #error "Select USB-OTG (TinyUSB) in the Tools menu."
#endif

#if !CONFIG_TINYUSB_MIDI_ENABLED
  #error "USB MIDI IS STILL DISABLED"
#endif

#include "USB.h"
#include "USBMIDI.h"

USBMIDI MIDI;

Adafruit_MCP23X17 mcp;

// PIN ASSIGNMENTS

const int touchPins[6] = {1, 2, 3, 4, 8, 9};

const int sliderPin = 5;

const int sdaPin = 44;
const int sclPin = 7;

// MCP23017 pins
const int encoderA = 0;
const int encoderB = 1;
const int encoderButton = 2;

const int button1 = 3;
const int button2 = 4;

const int mcpAddress = 0x20;

// MIDI SETTINGS

const int midiChannel = 1;
const int velocity = 100;

int octave = 4;
int instrumentMode = 0;

const int noteOffsets[6] = {
  0, 2, 4, 5, 7, 9
};

const int instruments[4] = {
  0,   // Grand piano
  27,  // Electric guitar
  80,  // Synth lead
  12   // Marimba
};

const char* instrumentNames[4] = {
  "Grand Piano",
  "Electric Guitar",
  "Synth Lead",
  "Marimba"
};

// TOUCH SETTINGS
uint32_t touchBaseline[6] = {0};

bool padPressed[6] = {false};
bool touchReady[6] = {false};

int activeNotes[6] = {0};

const float touchThreshold = 1.20;
const float releaseThreshold = 1.10;

// ROTARY ENCODER SETTINGS

int encoderValue = 64;
int lastEncoderState = 0;
int encoderSteps = 0;

const int encoderTransitions[16] = {
   0, -1,  1,  0,
   1,  0,  0, -1,
  -1,  0,  0,  1,
   0,  1, -1,  0
};

// BUTTON SETTINGS

const int buttonPins[3] = {
  button1,
  button2,
  encoderButton
};

bool buttonRaw[3] = {
  HIGH, HIGH, HIGH
};

bool buttonStable[3] = {
  HIGH, HIGH, HIGH
};

unsigned long buttonChanged[3] = {0};

const unsigned long debounceTime = 30;

// SLIDER SETTINGS

float filteredSlider = 0;

int lastVolume = -1;

unsigned long lastSliderTime = 0;

const unsigned long sliderInterval = 10;

bool mcpConnected = false;

const bool debugMode = true;

unsigned long lastDebugTime = 0;

void sendNoteOn(int note) {

  MIDI.noteOn(note, velocity, midiChannel);

  if (debugMode) {

    Serial.print("Note ON: ");
    Serial.println(note);
  }
}
void sendNoteOff(int note) {

  MIDI.noteOff(note, 0, midiChannel);

  if (debugMode) {

    Serial.print("Note OFF: ");
    Serial.println(note);
  }
}

// MIDI CONTROL rtreCHANGE

void sendControlChange(int controller, int value) {

  MIDI.controlChange(
    controller,
    value,
    midiChannel
  );

  if (debugMode) {

    Serial.print("Controller: ");
    Serial.print(controller);

    Serial.print(" | Value: ");
    Serial.println(value);
  }
}
// MIDI PROGRAM CHANGE

void sendProgramChange(int program) {

  MIDI.programChange(program, midiChannel);

  if (debugMode) {

    Serial.print("Instrument: ");
    Serial.println(instrumentNames[instrumentMode]);
  }
}

// AUTOMATIC TOUCH CALIBRATION

void calibrateTouch() {

  Serial.println("Calibrating touch pads...");
  Serial.println("Do not touch any pads!");

  uint64_t totals[6] = {0};

  for (int sample = 0; sample < 50; sample++) {

    for (int i = 0; i < 6; i++) {

      totals[i] += touchRead(touchPins[i]);
    }

    delay(10);
  }

  for (int i = 0; i < 6; i++) {

    touchBaseline[i] = totals[i] / 50;

    touchReady[i] = touchBaseline[i] > 0;

    Serial.print("Pad ");
    Serial.print(i + 1);

    Serial.print(" baseline: ");
    Serial.println(touchBaseline[i]);

    if (!touchReady[i]) {

      Serial.println("Invalid touch baseline!");
    }
  }

  Serial.println("Calibration complete!");
}

// READ CAPACITIVE TOUCH PADS

void readTouchPads() {

  for (int i = 0; i < 6; i++) {

    if (!touchReady[i]) {
      continue;
    }

    uint32_t value = touchRead(touchPins[i]);

    float pressLevel =
      touchBaseline[i] * touchThreshold;

    float releaseLevel =
      touchBaseline[i] * releaseThreshold;

    // Detect when a pad is touched
    if (!padPressed[i] && value > pressLevel) {

      padPressed[i] = true;

      activeNotes[i] = constrain(
        (octave + 1) * 12 + noteOffsets[i],
        0,
        127
      );

      sendNoteOn(activeNotes[i]);
    }

    // Detect when a pad is released
    else if (padPressed[i] &&
             value < releaseLevel) {

      padPressed[i] = false;

      sendNoteOff(activeNotes[i]);
    }
  }
}

// READ ROTARY ENCODER

void readEncoder(uint16_t inputs) {

  int a = bitRead(inputs, encoderA);
  int b = bitRead(inputs, encoderB);

  int currentState = (a << 1) | b;

  int transition =
    (lastEncoderState << 2) | currentState;

  encoderSteps += encoderTransitions[transition];

  lastEncoderState = currentState;

  int previousValue = encoderValue;

  if (encoderSteps >= 4) {

    encoderValue++;
    encoderSteps = 0;
  }

  else if (encoderSteps <= -4) {

    encoderValue--;
    encoderSteps = 0;
  }

  encoderValue = constrain(
    encoderValue,
    0,
    127
  );

  if (encoderValue != previousValue) {

    // MIDI CC 1: Modulation
    sendControlChange(1, encoderValue);
  }
}

// BUTTON ACTIONS

void buttonAction(int buttonIndex) {

  // Decrease octave
  if (buttonIndex == 0) {

    octave = max(1, octave - 1);

    Serial.print("Octave: ");
    Serial.println(octave);
  }

  // Increase octave
  else if (buttonIndex == 1) {

    octave = min(8, octave + 1);

    Serial.print("Octave: ");
    Serial.println(octave);
  }

  // Change instrument
  else if (buttonIndex == 2) {

    instrumentMode = (instrumentMode + 1) % 4;

    sendProgramChange(
      instruments[instrumentMode]
    );
  }
}

// BUTTON DEBOUNCING

void readButtons(uint16_t inputs) {

  unsigned long now = millis();

  for (int i = 0; i < 3; i++) {

    bool reading = bitRead(
      inputs,
      buttonPins[i]
    );

    if (reading != buttonRaw[i]) {

      buttonRaw[i] = reading;
      buttonChanged[i] = now;
    }

    if (now - buttonChanged[i] >= debounceTime) {

      if (reading != buttonStable[i]) {

        buttonStable[i] = reading;

        if (buttonStable[i] == LOW) {

          buttonAction(i);
        }
      }
    }
  }
}

// READ SLIDE POTENTIOMETER

void readSlider() {

  unsigned long now = millis();

  if (now - lastSliderTime < sliderInterval) {

    return;
  }

  lastSliderTime = now;

  int rawValue = analogRead(sliderPin);

  // Smooth analog readings
  filteredSlider =
    filteredSlider * 0.85 +
    rawValue * 0.15;

  int volume = map(
    (int)filteredSlider,
    0,
    4095,
    0,
    127
  );

  volume = constrain(volume, 0, 127);

  // Only transmit significant changes
  if (lastVolume == -1 ||
      abs(volume - lastVolume) >= 2 ||
      ((volume == 0 || volume == 127) &&
       volume != lastVolume)) {

    lastVolume = volume;

    // MIDI CC 7: Channel volume
    sendControlChange(7, volume);
  }
}

// INITIALIZE MCP23017

void initializeMCP() {

  Wire.begin(sdaPin, sclPin);

  Wire.setClock(100000);

  mcpConnected = mcp.begin_I2C(
    mcpAddress,
    &Wire
  );

  if (!mcpConnected) {

    Serial.println("ERROR: MCP23017 not detected!");
    Serial.println("Continuing without buttons and encoder.");

    return;
  }

  mcp.pinMode(encoderA, INPUT_PULLUP);
  mcp.pinMode(encoderB, INPUT_PULLUP);

  mcp.pinMode(encoderButton, INPUT_PULLUP);

  mcp.pinMode(button1, INPUT_PULLUP);
  mcp.pinMode(button2, INPUT_PULLUP);

  uint16_t inputs = mcp.readGPIOAB();

  lastEncoderState =
    (bitRead(inputs, encoderA) << 1) |
     bitRead(inputs, encoderB);

  for (int i = 0; i < 3; i++) {

    buttonRaw[i] = bitRead(
      inputs,
      buttonPins[i]
    );

    buttonStable[i] = buttonRaw[i];
  }

  Serial.println("MCP23017 connected!");
}

// SYSTEM STATUS

void printSystemStatus() {

  if (!debugMode) {
    return;
  }

  unsigned long now = millis();

  if (now - lastDebugTime >= 5000) {

    lastDebugTime = now;

    Serial.println("------------------------");

    Serial.print("Octave: ");
    Serial.println(octave);

    Serial.print("Volume: ");
    Serial.println(lastVolume);

    Serial.print("Modulation: ");
    Serial.println(encoderValue);

    Serial.print("Instrument: ");
    Serial.println(instrumentNames[instrumentMode]);

    Serial.print("MCP23017: ");
    Serial.println(
      mcpConnected ? "Connected" : "Disconnected"
    );

    Serial.println("USB MIDI: Enabled");

    Serial.println("------------------------");
  }
}

// SETUP

void setup() {

  Serial.begin(115200);

  // Start native USB MIDI
  MIDI.begin();

  USB.begin();

  delay(1500);

  Serial.println("========================");
  Serial.println("HALF-LIFE WEEK 3");
  Serial.println("ESP32-S3 MIDI KEYPAD");
  Serial.println("USB MIDI ENABLED");
  Serial.println("========================");

  // Configure analog input
  analogReadResolution(12);

  pinMode(sliderPin, INPUT);

  filteredSlider = analogRead(sliderPin);

  // Initialize MCP23017
  initializeMCP();

  // Calibrate capacitive touch pads
  calibrateTouch();

  // Set default instrument
  sendProgramChange(instruments[instrumentMode]);

  Serial.println("System ready!");
}

// MAIN LOOP

void loop() {

  if (mcpConnected) {

    uint16_t inputs = mcp.readGPIOAB();

    readEncoder(inputs);
    readButtons(inputs);
  }

  readTouchPads();

  readSlider();

  printSystemStatus();

  delay(1);
}

