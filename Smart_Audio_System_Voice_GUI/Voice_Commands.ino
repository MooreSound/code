void initVCM()
{ // Init the sensor
  while( !( DF2301Q.begin() ) ) {
    Serial.println("Communication with device failed, please check connection");
    delay(3000);
  }
  Serial.println("Begin ok!");
  setAudioInput(4);

  /**
   * @brief Set voice volume
   * @param voc - Volume value(1~7)
   */
 // DF2301Q.setVolume(7);

  /**
   * @brief Set mute mode
   * @param mode - Mute mode; set value 1: mute, 0: unmute
   */
  DF2301Q.setMuteMode(0);

  /**
   * @brief Set wake-up duration
   * @param wakeTime - Wake-up duration (0-255)
   */
  DF2301Q.setWakeTime(15);

  /**
   * @brief Get wake-up duration
   * @return The currently-set wake-up period
   */
  uint8_t wakeTime = 0;
  wakeTime = DF2301Q.getWakeTime();
  Serial.print("wakeTime = ");
  Serial.println(wakeTime);
}
void voiceControl()
{
 uint8_t CMDID = 0;
  CMDID = DF2301Q.getCMDID();
  if(CMDID == 1) {
    playVoice(34);
    prevMode = mode;
    mode = 4;
  playVoice(34);

  }
  if(CMDID == 92) {
    
    digitalWrite(btPlay, HIGH);
    delay(100);
    digitalWrite(btPlay, LOW);
    setAudioInput(1);
    mode = prevMode;
  }
  if(CMDID == 93) {
   
    digitalWrite(btPlay, HIGH);
    delay(100);
    digitalWrite(btPlay, LOW);
    mode = prevMode;
  
  }if(CMDID == 10) {
   
    digitalWrite(btPlay, HIGH);
    delay(100);
    digitalWrite(btPlay, LOW);
    mode = prevMode;
  
  }
  if(CMDID == 34) {
    setAudioInput(1);
    mode = 1;
    prevMode = mode;
  }
  if(CMDID == 95) {
    digitalWrite(btNext, HIGH);
    delay(100);
    digitalWrite(btNext, LOW);
    mode = prevMode;
  }
  if(CMDID == 94) {
    digitalWrite(btPrev, HIGH);
    delay(100);
    digitalWrite(btPrev, LOW);
    mode = prevMode;
  }
  if(CMDID == 20) {
    setAudioInput(1);
    digitalWrite(btPlay, HIGH);
    delay(100);
    digitalWrite(btPlay, LOW);
    mode = prevMode;
  }
  if(CMDID == 21) {
    digitalWrite(btPlay, HIGH);
    delay(100);
    digitalWrite(btPlay, LOW);
    mode = prevMode;
  }
  if(CMDID == 5) {
   mode = 2;
   prevMode = mode;
   setAudioInput(3);
   initFM();
  }
  if(CMDID == 6) {
    mode = 3;
    prevMode = mode;
    setAudioInput(2);
  }
  if(CMDID == 8) {
    mode = 2;
     prevMode = mode;
   setAudioInput(3);
   channel = radio.seekUp();
  }
  if(CMDID == 9) {
    mode = 2;
     prevMode = mode;
   setAudioInput(3);
   channel = radio.seekDown();
  }
  if(CMDID == 97) {
    volUp();
    displayVol();
    mode = prevMode;
  }
  if(CMDID == 98) {
    volDown();
  displayVol();
    mode = prevMode;
  }
    if(CMDID == 91) {
   mute();
    mode = prevMode;
  }
  if(CMDID == 90) {
   unmute();
    mode = prevMode;
  }
  if(CMDID == 13) {
   sayTime();
    mode = prevMode;
  }
}