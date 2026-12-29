void initSpeech()
{
  Serial.println(F("DFRobot DFPlayer Mini Demo"));
  Serial.println(F("Initializing DFPlayer ... (May take 3~5 seconds)"));
  
  if (!myDFPlayer.begin(Serial1)) {  //Use softwareSerial to communicate with mp3.
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    while(true);
  }
  Serial.println(F("DFPlayer Mini online."));
  
  myDFPlayer.setTimeOut(500); //Set serial communictaion time out 500ms
  
  //----Set volume----
  myDFPlayer.volume(30);  //Set volume value (0~30).

}

void playVoice(int voice)
{
  dfpState = digitalRead(dfpBusy);
  myDFPlayer.playFolder(1, voice);
  delay(100);
  
  setAudioInput(4);
  unmute();
  delay(1000);
  
 
}

void sayNumber(long n) {
  if (n<0) {
  playVoice(1);
  } else if (n==0) {
    playVoice(1);
  } else {
   /* if (n>=1000) {
      int thousands = n / 1000;
      sayNumber(thousands);
     text2speech.sayText("Thousand");
      n %= 1000;
      if ((n > 0) && (n<100));
    }*/
    if (n>=100) {
      int hundreds = n / 100;
      sayNumber(hundreds);
      playVoice(29);
      n %= 100;
      if (n > 0);
    }
    if (n>19) {
      int tens = n / 10;
      switch (tens) {
        case 2: playVoice(21); break;
        case 3: playVoice(22); break;
        case 4: playVoice(23);  break;
        case 5: playVoice(24); break;
        case 6: playVoice(25); break;
        case 7: playVoice(26); break;
        case 8: playVoice(27); break;
        case 9: playVoice(28); break;
      }
      n %= 10;
    }
    switch(n) {
      case 1: playVoice(2); break;
      case 2: playVoice(3); break;
      case 3: playVoice(4); break;
      case 4: playVoice(5); break;
      case 5: playVoice(6); break;
      case 6: playVoice(7); break;
      case 7: playVoice(8); break;
      case 8: playVoice(9); break;
      case 9: playVoice(10); break;
      case 10: playVoice(11); break;
      case 11: playVoice(12); break;
      case 12: playVoice(13); break;
      case 13: playVoice(14); break;
      case 14: playVoice(15); break;
      case 15: playVoice(16); break;
      case 16: playVoice(17); break;
      case 17: playVoice(18); break;
      case 18: playVoice(19); break;
      case 19: playVoice(20); break;
    }
  }
}

void sayTime() 
{
  DateTime now = rtc.now();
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
  playVoice(30);
  sayNumber(thisHour);
  if(thisMin == 0){
    playVoice(33);
  }
  else if(thisMin < 10){
    sayNumber(0);
    sayNumber(thisMin);
  }else {
  sayNumber(thisMin);
  }
  if(now.hour() >= 12){
  playVoice(32);
  } else {
  playVoice(31);
  }
}