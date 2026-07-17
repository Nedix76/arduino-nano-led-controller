#include <FastLED.h>

// --- Konfiguracja LED ---
#define NUM_LEDS    150
#define DATA_PIN    6       // Pin cyfrowy w Arduino Nano
#define LED_TYPE    WS2812B
#define COLOR_ORDER GRB
CRGB leds[NUM_LEDS];

// --- Zmienne stanu (Sterowanie) ---
bool ledPower = true;
uint8_t ledBrightness = 64;
uint8_t ledMode = 0;        
uint16_t ledSpeed = 30; 

CRGB color1 = CRGB::Red;
CRGB color2 = CRGB::Green;
CRGB color3 = CRGB::Blue;

unsigned long lastUpdate = 0;

void setup() {
  Serial.begin(9600); // Standardowa prędkość dla Nano

  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(ledBrightness);
  FastLED.clear();
  FastLED.show();

  // Wyświetlenie menu na starcie
  printMenu();
}

void loop() {
  // 1. Obsługa komend z Serial Monitora
  if (Serial.available() > 0) {
    handleSerialCommands();
  }

  // 2. Aktualizacja efektów świetlnych
  runLedEffects();
}

// --- Funkcja wyświetlająca Menu Pomocy ---
void printMenu() {
  Serial.println(F("\n=== LED CONTROLLER NANO - MENU KOMEND ==="));
  Serial.println(F("Wpisz komende i nacisnij Enter:"));
  Serial.println(F("  p1 / p0       - Wlacz (1) / Wylacz (0) system"));
  Serial.println(F("  b[0-255]      - Ustaw jasnosc (np. b128)"));
  Serial.println(F("  s[5-150]      - Ustaw predkosc (np. s30)"));
  Serial.println(F("  m[0-7]        - Wybierz tryb animacji (np. m1)"));
  Serial.println(F("  c1#HEX        - Ustaw Kolor 1 (np. c1#FF0000)"));
  Serial.println(F("  c2#HEX        - Ustaw Kolor 2 (np. c2#00FF00)"));
  Serial.println(F("  c3#HEX        - Ustaw Kolor 3 (np. c3#0000FF)"));
  Serial.println(F("  ?             - Wyswietl to menu ponownie"));
  Serial.println(F("=========================================\n"));
}

// --- Konwersja HEX (String) na CRGB dla Arduino Nano ---
CRGB hexToCRGB(String hexStr) {
  hexStr.replace("#", ""); // Usuń płotek jeśli jest
  long hexColor = strtol(hexStr.c_str(), NULL, 16);
  CRGB color;
  color.r = (hexColor >> 16) & 0xFF;
  color.g = (hexColor >> 8) & 0xFF;
  color.b = hexColor & 0xFF;
  return color;
}

// --- Analiza i przetwarzanie wpisanych komend ---
void handleSerialCommands() {
  String input = Serial.readStringUntil('\n');
  input.trim(); // Usuń białe znaki / entery

  if (input.length() == 0) return;

  char cmd = input.charAt(0);

  // Menu pomocy
  if (cmd == '?') {
    printMenu();
    return;
  }

  // Zasilanie: p1 lub p0
  if (cmd == 'p' || cmd == 'P') {
    int val = input.substring(1).toInt();
    ledPower = (val == 1);
    Serial.print(F("Zasilanie: "));
    Serial.println(ledPower ? F("ON") : F("OFF"));
  }
  // Jasność: b120
  else if (cmd == 'b' || cmd == 'B') {
    int val = input.substring(1).toInt();
    ledBrightness = constrain(val, 0, 255);
    FastLED.setBrightness(ledBrightness);
    Serial.print(F("Jasnosc: "));
    Serial.println(ledBrightness);
  }
  // Prędkość: s50
  else if (cmd == 's' || cmd == 'S') {
    int val = input.substring(1).toInt();
    ledSpeed = constrain(val, 5, 150);
    Serial.print(F("Predkosc: "));
    Serial.println(ledSpeed);
  }
  // Tryb: m2
  else if (cmd == 'm' || cmd == 'M') {
    int val = input.substring(1).toInt();
    ledMode = constrain(val, 0, 7);
    Serial.print(F("Zmieniono tryb na: "));
    Serial.println(ledMode);
  }
  // Kolory: c1#FF0000, c2#00FF00, c3#0000FF
  else if ((cmd == 'c' || cmd == 'C') && input.length() >= 9) {
    char colorNum = input.charAt(1);
    String hexVal = input.substring(2);

    if (colorNum == '1') {
      color1 = hexToCRGB(hexVal);
      Serial.println(F("Zaktualizowano Kolor 1"));
    } else if (colorNum == '2') {
      color2 = hexToCRGB(hexVal);
      Serial.println(F("Zaktualizowano Kolor 2"));
    } else if (colorNum == '3') {
      color3 = hexToCRGB(hexVal);
      Serial.println(F("Zaktualizowano Kolor 3"));
    }
  } else {
    Serial.println(F("Nieznana komenda. Wpisz '?' aby zobaczyc menu."));
  }
}

// --- Silnik efektów (Niezmieniony, zoptymalizowany pod millis()) ---
void runLedEffects() {
  static uint8_t breatheIndex = 0;
  static bool breatheUp = true;
  static int cylonPos = 0;
  static bool cylonDir = true;
  
  if (!ledPower) {
    FastLED.clear();
    FastLED.show();
    delay(50);
    return;
  }

  unsigned long currentMillis = millis();
  uint16_t currentDelay = 40;

  switch (ledMode) {
    case 0: currentDelay = 40; break;
    case 1: currentDelay = ledSpeed / 2 + 5; break;
    case 2: currentDelay = ledSpeed + 10; break;
    case 3: currentDelay = ledSpeed * 3 + 10; break;
    case 4: currentDelay = ledSpeed / 4 + 2; break;
    case 5: currentDelay = ledSpeed / 3 + 5; break;
    case 6: currentDelay = 100; break;
    case 7: currentDelay = ledSpeed / 2 + 5; break;
  }

  if (currentMillis - lastUpdate >= currentDelay) {
    lastUpdate = currentMillis;

    switch (ledMode) {
      case 0:
        fill_solid(leds, NUM_LEDS, color1);
        FastLED.show();
        break;

      case 1: {
        static uint8_t gHue = 0;
        gHue++;
        fill_rainbow(leds, NUM_LEDS, gHue, 7);
        FastLED.show();
        break;
      }

      case 2: {
        static uint8_t strobeStep = 0;
        if (strobeStep == 0) fill_solid(leds, NUM_LEDS, color1);
        else if (strobeStep == 1) fill_solid(leds, NUM_LEDS, color2);
        else if (strobeStep == 2) fill_solid(leds, NUM_LEDS, color3);
        else FastLED.clear();
        
        FastLED.show();
        strobeStep = (strobeStep + 1) % 4;
        break;
      }

      case 3: {
        static bool flip = false;
        flip = !flip;
        for (int i = 0; i < NUM_LEDS; i++) {
          if (i < NUM_LEDS / 2) leds[i] = flip ? color1 : CRGB::Black;
          else leds[i] = flip ? CRGB::Black : color3;
        }
        FastLED.show();
        break;
      }

      case 4:
        if (breatheUp) {
          breatheIndex++;
          if (breatheIndex >= 255) breatheUp = false;
        } else {
          breatheIndex--;
          if (breatheIndex <= 5) breatheUp = true;
        }
        fill_solid(leds, NUM_LEDS, color1);
        FastLED.setBrightness(map(breatheIndex, 0, 255, 0, ledBrightness));
        FastLED.show();
        break;

      case 5:
        fadeToBlackBy(leds, NUM_LEDS, 40);
        leds[cylonPos] = color1;
        
        if (cylonDir) {
          cylonPos++;
          if (cylonPos >= NUM_LEDS - 1) cylonDir = false;
        } else {
          cylonPos--;
          if (cylonPos <= 0) cylonDir = true;
        }
        FastLED.show();
        break;

      case 6:
        fill_gradient_RGB(leds, 0, color1, (NUM_LEDS / 2), color2);
        fill_gradient_RGB(leds, (NUM_LEDS / 2), color2, (NUM_LEDS - 1), color3);
        FastLED.show();
        break;

      case 7:
        fadeToBlackBy(leds, NUM_LEDS, 20);
        if (random8() < 60) {
          int p = random16(NUM_LEDS);
          uint8_t r = random8(3);
          leds[p] = (r == 0) ? color1 : ((r == 1) ? color2 : color3);
        }
        FastLED.show();
        break;
    }
    
    if (ledMode != 4) {
      FastLED.setBrightness(ledBrightness);
    }
  }
}
