int lightPin = 0; //how bright the light is
int latchPin = 11;//controls when the shift register updates LED outputs
int clockPin = 9;//timing signal for the shift register
int dataPin = 12;//pin where we send the LED on/off pin
int leds = 0; //which leds should be turned on(each bit is a LED)

void setup()//function that runs once as the arduino turns on
{
  pinMode(latchPin,OUTPUT);//all 3 sends signals to the shift register for setup
  pinMode(dataPin,OUTPUT);
  pinMode(clockPin,OUTPUT);
}


void updateShiftRegister()//function called later in the main loop(sends the updated led pattern to the shift reg)
{
  digitalWrite(latchPin,LOW);//prepares the shift register for new data
  shiftOut(dataPin,clockPin,LSBFIRST,leds);//sends 8 bits(off/on info) to the shift register
  digitalWrite(latchPin,HIGH);//apply the new data to the LEDS
  
}

void loop()//main loop runs continously after startup until terminated
{
  int reading = analogRead(lightPin);//read the light level 0-1023
  //convert the 1023 numbers to 0-8 LEDS to turn on
  int numLEDSLit = reading/57; //1023/9/2 (scaling number)
  if(numLEDSLit > 8) numLEDSLit = 8;//make sure that it does not try to light more than 8 LEDs(theres only 8!)
  leds = 0; //no LEDS lit to start
  //turn on the first Leds(numLEDSLit)
  for (int i = 0; i<numLEDSLit;i++){
    leds = leds + (1 <<i); //sets the i bit
  }
  updateShiftRegister(); //calls the function to update the LED pattern
}