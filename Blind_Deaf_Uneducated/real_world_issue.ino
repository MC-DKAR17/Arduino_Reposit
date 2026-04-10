const int white_led = 13;
const int buzz = 8;
const int dotDuration = 200; // The speed of the Morse code (lower is faster)

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 
#define OLED_RESET    -1 

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Morse code alphabet (A-Z)
const char* morseTable[] = {
  ".-",   // A
  "-...", // B
  "-.-.", // C
  "-..",  // D
  ".",    // E
  "..-.", // F
  "--.",  // G
  "....", // H
  "..",   // I
  ".---", // J
  "-.-",  // K
  ".-..", // L
  "--",   // M
  "-.",   // N
  "---",  // O
  ".--.", // P
  "--.-", // Q
  ".-.",  // R
  "...",  // S
  "-",    // T
  "..-",  // U
  "...-", // V
  ".--",  // W
  "-..-", // X
  "-.--", // Y
  "--.."  // Z
};

void setup() {
    Serial.begin(9600);
    pinMode(white_led, OUTPUT);
    pinMode(buzz, OUTPUT); // Ensure buzzer is set as output

    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
      for(;;); 
    }
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
}

void loop() {
  String message = "HELLO"; 
  message.toUpperCase(); // Ensure letters match our table
  
  displayOnOLED(message); 

  for (int i = 0; i < message.length(); i++) {
    sendToMorseHardware(message[i]);
    delay(dotDuration * 3); // Space between letters
  }
  
  delay(5000); 
}

void displayOnOLED(String text) {
  display.clearDisplay();
  display.setTextSize(2);      
  display.setCursor(0, 10);     
  display.println(text);
  display.display();           
}

void sendToMorseHardware(char c) {
  if (c == ' ') {
    delay(dotDuration * 7); // Space between words
    return;
  }

  // Find index (A=0, B=1, etc.)
  if (c >= 'A' && c <= 'Z') {
    const char* dotsDashes = morseTable[c - 'A'];
    
    for (int i = 0; dotsDashes[i] != '\0'; i++) {
      char symbol = dotsDashes[i];
      
      // Turn ON
      digitalWrite(white_led, HIGH);
      tone(buzz, 1000); 

      // Duration for Dot or Dash
      if (symbol == '.') {
        delay(dotDuration);
      } else if (symbol == '-') {
        delay(dotDuration * 3);
      }

      // Turn OFF
      digitalWrite(white_led, LOW);
      noTone(buzz);
      
      delay(dotDuration); // Gap between dots/dashes of the same letter
    }
  }
}