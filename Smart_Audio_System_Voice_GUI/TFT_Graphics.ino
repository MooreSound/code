void initDisplay()
{
  #ifdef USE_ADAFRUIT_SHIELD_PINOUT
  Serial.println(F("Using Adafruit 2.8\" TFT Arduino Shield Pinout"));
#else
  Serial.println(F("Using Adafruit 2.8\" TFT Breakout Board Pinout"));
#endif

  Serial.print("TFT size is "); Serial.print(tft.width()); Serial.print("x"); Serial.println(tft.height());

  tft.reset();

  uint16_t identifier = tft.readID();

  if(identifier == 0x9325) {
    Serial.println(F("Found ILI9325 LCD driver"));
  } else if(identifier == 0x9328) {
    Serial.println(F("Found ILI9328 LCD driver"));
  } else if(identifier == 0x7575) {
    Serial.println(F("Found HX8347G LCD driver"));
  } else if(identifier == 0x9341) {
    Serial.println(F("Found ILI9341 LCD driver"));
  } else if(identifier == 0x8357) {
    Serial.println(F("Found HX8357D LCD driver"));
  } else {
    Serial.print(F("Unknown LCD driver chip: "));
    Serial.println(identifier, HEX);
    Serial.println(F("If using the Adafruit 2.8\" TFT Arduino shield, the line:"));
    Serial.println(F("  #define USE_ADAFRUIT_SHIELD_PINOUT"));
    Serial.println(F("should appear in the library header (Adafruit_TFT.h)."));
    Serial.println(F("If using the breakout board, it should NOT be #defined!"));
    Serial.println(F("Also if using the breakout, double-check that all wiring"));
    Serial.println(F("matches the tutorial."));
    return;
  }

  tft.begin(identifier);


 
  tft.setRotation(1);
  tft.fillScreen(BLACK);
  tft.setCursor(0, 0);
  tft.setTextColor(WHITE);  tft.setTextSize(3);
   tft.println("Smart Voice");
   tft.println("Controlled");
   tft.println("Audio Player");
    
    }

    void updateDisplay()
    {
      tft.fillScreen(BLACK);
       DateTime now = rtc.now();
       char buffer [16];
uint8_t thisSec, thisMin, thisHour;
thisSec = now.second();
thisMin = now.minute();
if(now.hour() >= 13){
thisHour = now.hour() - 12;
}else if(now.hour() == 0){
thisHour = 12;
}else {
  thisHour = now.hour();
}
sprintf (buffer, "%02d:%02d", thisHour, thisMin);
tft.setTextColor(WHITE);
tft.setTextSize(3);
tft.setCursor(100,150);
tft.print(buffer);
if(now.hour() >= 12){
tft.print(" PM");
}else {
tft.print(" AM");
}
switch(mode){
   
    case 1:
     btScreen();
    
    break;

    case 2:
     radioScreen();
    
    break;

    case 3:
     auxScreen();
    
    break;

    case 4:
     vcScreen();
    
    break;
}


}



void btScreen()
{
  
  tft.setCursor(0, 0);
  tft.setTextColor(WHITE);  tft.setTextSize(2);
  tft.println("Bluetooth");
  tft.setCursor(0, 15);
tft.setTextSize(3);
switch(btStatus){
   
    case 1:
     tft.setTextColor(BLUE);
       tft.print("BT Active");
    
    break;
    case 0:
     tft.setTextColor(BLUE);
       tft.print("Paused");
    
    break;

}

}

void radioScreen()
{
 
  tft.setCursor(0, 0);
  tft.setTextColor(WHITE);  tft.setTextSize(2);
  tft.println("FM Radio");
  tft.setCursor(0, 15);
tft.setTextSize(3);
tft.setTextColor(GREEN);
 tft.print((float)channel/10, 1);
 tft.println(" MHZ");

  radio.readRDS(rdsBuffer, 1000);
      tft.println(rdsBuffer);    


}

void auxScreen()
{
  
  tft.setCursor(0, 0);
  tft.setTextColor(WHITE);  tft.setTextSize(2);
  tft.println("AUX");
  tft.setCursor(0, 15);



}

void vcScreen()
{
  
  tft.setCursor(0, 0);
  tft.setTextColor(WHITE);  tft.setTextSize(2);
  tft.println("Voice Control");
  tft.setCursor(0, 15);

tft.setTextSize(3);

     tft.setTextColor(RED);
       tft.print("Listening");

}
void displayVol()
{
  tft.setTextSize(2);
tft.setCursor(100,180);
tft.print("Volume ");
tft.print(volume);
int volumeScaled = map(volume, 0, 30, 0, 320);
tft.fillRect(0, 220, volumeScaled, 0, WHITE);
delay(1000);
}
