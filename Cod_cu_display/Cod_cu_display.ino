#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 32 
#define OLED_RESET    -1 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int pinSenzor = A0;
const int nrMostre = 1000; 

float scara_zero = 0;
float factor_calibrare = 250; // Ajustează-l cu sticla de apă dacă e nevoie

void setup() {
  Serial.begin(9600);

  // Initializare OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); 
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(20, 10);
  display.println("CALIBRARE 0...");
  display.display();

  delay(2000); 

  // Calculare TARA (Punctul zero)
  long suma_initiala = 0;
  for (int i = 0; i < 3000; i++) {
    suma_initiala += analogRead(pinSenzor);
    if(i % 500 == 0) { // Mic efect vizual de incarcare
       display.print(".");
       display.display();
    }
  }
  scara_zero = (float)suma_initiala / 3000;

  display.clearDisplay();
  display.setCursor(30, 10);
  display.println("CANTAR GATA!");
  display.display();
  delay(1000);
}

void loop() {
  long suma_loop = 0;
  for (int i = 0; i < nrMostre; i++) {
    suma_loop += analogRead(pinSenzor);
  }
  
  float medie_actuala = (float)suma_loop / nrMostre;
  float variatie = abs(medie_actuala - scara_zero);
  
  // Prag de liniste (Deadband) - daca variatia e sub 0.1, afisam 0
  float greutate_grame = (variatie > 0.1) ? (variatie * factor_calibrare) : 0;

  // --- AFISARE PE OLED ---
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Greutatea (Mare)
  display.setTextSize(2); 
  display.setCursor(10, 5);
  display.print(greutate_grame, 1);
  display.print(" g");

  // Detalii Brute (Mic, jos)
  display.setTextSize(1);
  display.setCursor(0, 24);
  display.print("V: "); display.print(variatie, 2);
  display.print("  S: "); display.print(medie_actuala, 0);
  
  // O mica linie de decor care se umple (pana la 1kg)
  int bara = map((int)greutate_grame, 0, 1000, 0, 128);
  display.drawRect(0, 31, 128, 1, SSD1306_WHITE);
  display.fillRect(0, 31, constrain(bara, 0, 128), 1, SSD1306_WHITE);
  
  display.display(); 
  
  delay(50); 
}