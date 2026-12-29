#include <DFRobotDFPlayerMini.h>

#include <Si4703_Breakout.h>

#include <RTClib.h>

#include <Wire.h>
#include <SPI.h>
#include <DFRobot_DF2301Q.h>
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_TFTLCD.h> // Hardware-specific library

DFRobot_DF2301Q_I2C DF2301Q;

RTC_DS3231 rtc;

DFRobotDFPlayerMini myDFPlayer;

char daysOfTheWeek[7][12] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

const int lightSensePin = A6;
const int backlightPin = 13;
const int fmReset = 2;


const int selectA = 7;
const int selectB = 8;
const int btPlay = 5;
const int btNext = 3;
const int btPrev = 4;
const int btMute = 6;
const int dfpBusy = A5;
const int asMute = A4;
const int modeButton = 31;
const int playButton = 33;
const int nextButton = 35;
const int prevButton = 37;
const int volUpButton = 39;
const int volDnButton = 41;


unsigned long previousMillis = 0; 
unsigned long previousMillis2 = 0; 

int mode = 1;
int prevMode = 1;
int btStatus = 0;
int dfpState = 1;

long buttonTimer = 0;
long longPressTime = 1000;

Si4703_Breakout radio(fmReset, 20, 21);
int channel = 1043;
int volume = 25;
char rdsBuffer[10];
int volumeScaled = map(volume, 0, 30, 0, 255);

boolean buttonActive = false;
boolean longPressActive = false;
#define BOXSIZE 40

// The control pins for the LCD can be assigned to any digital or
// analog pins...but we'll use the analog pins as this allows us to
// double up the pins with the touch screen (see the TFT paint example).
#define LCD_CS A3 // Chip Select goes to Analog 3
#define LCD_CD A2 // Command/Data goes to Analog 2
#define LCD_WR A1 // LCD Write goes to Analog 1
#define LCD_RD A0 // LCD Read goes to Analog 0

#define LCD_RESET -1 // Can alternately just connect to Arduino's reset pin
// Assign human-readable names to some common 16-bit color values:
#define	BLACK   0x0000
#define	BLUE    0x001F
#define	RED     0xF800
#define	GREEN   0x07E0
#define CYAN    0x07FF
#define MAGENTA 0xF81F
#define YELLOW  0xFFE0
#define WHITE   0xFFFF

Adafruit_TFTLCD tft(LCD_CS, LCD_CD, LCD_WR, LCD_RD, LCD_RESET);

const byte csPin           = 53;       // MCP42100 chip select pin
const int  maxPositions    = 256;     // wiper can move from 0 to 255 = 256 positions
const long rAB             = 100000;  // 100k pot resistance between terminals A and B
const byte rWiper          = 125;     // 125 ohms pot wiper resistance
const byte pot0            = 0x11;    // pot0 addr
const byte pot1            = 0x12;    // pot1 addr
const byte potBoth         = 0x13;    // pot0 and pot1 simultaneous addr
const byte pot0Shutdown    = 0x21;    // pot0 shutdown
const byte pot1Shutdown    = 0x22;    // pot1 shutdown
const byte potBothShutdown = 0x23;    // pot0 and pot1 simultaneous shutdown



void setup()
{
  pinMode(selectA, OUTPUT);
  pinMode(selectB, OUTPUT);
  pinMode(btPlay, OUTPUT);
  pinMode(btPrev, OUTPUT);
  pinMode(btNext, OUTPUT);
  pinMode(dfpBusy, INPUT_PULLUP);
  pinMode(asMute, OUTPUT);

 pinMode(modeButton, INPUT_PULLUP);
 pinMode(playButton, INPUT_PULLUP);
 pinMode(nextButton, INPUT_PULLUP);
 pinMode(prevButton, INPUT_PULLUP);
 pinMode(volUpButton, INPUT_PULLUP);
 pinMode(volDnButton, INPUT_PULLUP);

  SPI.begin();
 Serial.begin(115200);
  Serial1.begin(9600);

  if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    Serial.flush();
    while (1) delay(10);
  }

  if (rtc.lostPower()) {
    Serial.println("RTC lost power, let's set the time!");
    // When time needs to be set on a new device, or after a power loss, the
    // following line sets the RTC to the date & time this sketch was compiled
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    // This line sets the RTC with an explicit date & time, for example to set
    // January 21, 2014 at 3am you would call:
    // rtc.adjust(DateTime(2014, 1, 21, 3, 0, 0));
  }

  initDisplay();

  initVCM();
  initSpeech();

 
}

void loop() // run over and over again
{
  int brightnessValue = analogRead(lightSensePin);
int brightness = map(brightnessValue, 0, 1023, 50, 255);
analogWrite(backlightPin, brightness);
btStatus = digitalRead(btMute);
int modeState = digitalRead(modeButton);
int playState = digitalRead(playButton);
int nextState = digitalRead(nextButton);
int prevState = digitalRead(prevButton);
int volUpState = digitalRead(volUpButton);
int volDnState = digitalRead(volDnButton);


if(btStatus == 1){
  setAudioInput(1);
  unmute();
  prevMode = mode;
  mode = 1;
}

  
 
  switch(mode){
    case 1:
    setAudioInput(1);
    break;

    case 2:
    setAudioInput(3);
    break;

    case 3:
    setAudioInput(2);
    break;
     
    case 4:
    setAudioInput(4);
    break;
  }

  
     unsigned long currentMillis = millis();



 if (currentMillis - previousMillis2 >= 1500) {
   // save the last time you blinked the LED
    previousMillis2 = currentMillis;
    updateDisplay();
  }
  
   
if(playState == LOW){
  if(mode == 1){
    unmute();
    digitalWrite(btPlay, HIGH);
    delay(100);
    digitalWrite(btPlay, LOW);
} else{
  mute();
}
 delay(200);
  }
  if(nextState == LOW){
  if(mode == 1){
     digitalWrite(btNext, HIGH);
    delay(100);
    digitalWrite(btNext, LOW);
} else if(mode == 2){
 channel = radio.seekUp();
}
 delay(200);
  }
  if(prevState == LOW){
  if(mode == 1){
     digitalWrite(btPrev, HIGH);
    delay(100);
    digitalWrite(btPrev, LOW);
} else if(mode == 2){
 channel = radio.seekDown();
}
 delay(200);
  }
 if(volUpState == LOW){
  unmute();
   volUp();
    displayVol();
 delay(200);
  }
  if(volDnState == LOW){
  unmute();
   volDown();
    displayVol();
 delay(200);
  }
  if(modeState == LOW){
    mode++;
    if(mode >= 4){
      mode = 1;
    }
    delay(200);
  }

 voiceControl();

      
 }
 


