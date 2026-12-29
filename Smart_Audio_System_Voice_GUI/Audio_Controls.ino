void setPotWiper(int addr, int pos) {

  pos = constrain(pos, 0, 255);            // limit wiper setting to range of 0 to 255

  digitalWrite(csPin, LOW);                // select chip
  SPI.transfer(addr);                      // configure target pot with wiper position
  SPI.transfer(pos);
  digitalWrite(csPin, HIGH);               // de-select chip
}

void setAudioInput(int input)
{
  if(input == 1)
{digitalWrite(selectA, LOW);
digitalWrite(selectB, LOW);
}
else if(input == 2)
{digitalWrite(selectA, HIGH);
digitalWrite(selectB, LOW);
}
else if(input == 3)
{digitalWrite(selectB, HIGH);
digitalWrite(selectA, LOW);
}
else if(input == 4)
{digitalWrite(selectB, HIGH);
digitalWrite(selectA, HIGH);
}


}

void volUp(){
int volumeScaled = map(volume, 0, 30, 0, 255);

  volume++;
  if(volume >= 30){
    volume = 30;
  }
  setPotWiper(potBoth, volumeScaled);
}
void volDown(){
int volumeScaled = map(volume, 0, 30, 0, 255);
 
  
  volume--;
  if(volume <= 0){
    volume = 0;
   mute();
  }
   setPotWiper(potBoth, volumeScaled);
  }

  void mute(){
    setPotWiper(potBothShutdown, 0);
    digitalWrite(asMute, HIGH);

  }

  void unmute(){
 int volumeScaled = map(volume, 0, 30, 0, 255);

   setPotWiper(potBoth, volumeScaled);
   digitalWrite(asMute, LOW);

  }

