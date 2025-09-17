#include <Arduino.h>
#include <Adafruit_LiquidCrystal.h>
#include <WiFi.h>

// LCD
#define LCD_RS 2
#define LCD_ENABLE 1
#define LCD_D4 39
#define LCD_D5 40
#define LCD_D6 41
#define LCD_D7 42

//RGN

#define RGBLED_B_PIN 26
#define RGBLED_G_PIN 21
#define RGBLED_R_PIN 33

//PWM Chanels
 
#define PWM1_Ch    5
#define PWM2_Ch    6
#define PWM3_Ch    7

// PWM Resolution and Frequency
 
#define PWM_Res   8
#define PWM_Freq  5000

    const char* ssid = "internal.IOT.NextGen";
    const char* pass = "IoTlab32768";
    IPAddress localIP;

    static Adafruit_LiquidCrystal lcd(LCD_RS, LCD_ENABLE, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

void setup() {
    lcd.clear();
    lcd.begin(16,2); 

    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, pass);

    while (WiFi.status() != WL_CONNECTED) {
    //Drop some info on display about connecting
        lcd.print(WiFi.status());
        lcd.setCursor(0,1);
        lcd.print("Connecting...");
        delay(2000);        
  }
    lcd.clear();
    lcd.print("Connected");
    lcd.setCursor(0,1);
    lcd.print(WiFi.localIP());
    delay(5000);
    WiFi.disconnect();

    ledcSetup(PWM1_Ch, PWM_Freq, PWM_Res);
    ledcSetup(PWM2_Ch, PWM_Freq, PWM_Res);
    ledcSetup(PWM3_Ch, PWM_Freq, PWM_Res);
    ledcAttachPin(RGBLED_R_PIN, PWM1_Ch);
    ledcAttachPin(RGBLED_G_PIN, PWM2_Ch);
    ledcAttachPin(RGBLED_B_PIN, PWM3_Ch);
    delay(100);
    ledcWrite(PWM1_Ch,0);
    ledcWrite(PWM2_Ch,0);
    ledcWrite(PWM3_Ch,0);
}

void loop() {

   while (WiFi.status() != WL_CONNECTED) {
    //Drop some info on display about connecting
        lcd.clear();
        lcd.print("Disconnected...");
        delay(5000);

 for (int color = 5;color <= 7; color++){
      // Increase brightness
  for (int dutyCycle = 0; dutyCycle <= 100; dutyCycle++) {
    // Gradually increase duty cycle for Red LED
    ledcWrite(color, dutyCycle);
    delay(20); // Delay for smooth transition
  }
 
  delay(100);
 
  // Decrease brightness
  for (int dutyCycle = 100; dutyCycle >= 0; dutyCycle--) {
    // Gradually decrease duty cycle for Red LED
    ledcWrite(color, dutyCycle);
    delay(20); // Delay for smooth transition
  }
  }
    }
    
}