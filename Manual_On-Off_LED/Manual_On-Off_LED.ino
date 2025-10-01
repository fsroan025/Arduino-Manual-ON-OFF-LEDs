// THIS PROGRAM CONTROLS THE ON/OFF STATUS OF 8 LEDs CONNECTED BY A 74HC595 IC SHIFT REGISTER
//    THE CONTROLS ARE HANDLED THROUGH THE SERIAL MONITOR, WHERE TYPING A NUMBER FROM 1 TO 8 CHANGES
//        THE CORRESPONDING LED'S STATUS
//    TYPING 'x' TURNS OFF ALL LEDs; TYPING 'y' TURNS ON ALL LEDs
int latchPin = 11;
int clockPin = 9;  // equivalent to #define Pin #
int dataPin = 12;

byte leds = 0;  // used to hold pattern for LEDs. 'byte' represents numbers using 8 bits
                // where each bit can be either on or off

int index;

int array[8] = {0,0,0,0,0,0,0,0};

void setup() {
  // put your setup code here, to run once:
  pinMode(latchPin, OUTPUT);
  pinMode(dataPin, OUTPUT);
  pinMode(clockPin, OUTPUT);

  updateShiftRegister();

  Serial.begin(9600);

  //while(!Serial); // Wait until Serial is ready; only necessary for Arduino Leonardo, not UNO
  Serial.println("");
  Serial.println("Enter LED Number 1 to 8, 'x' to clear, or 'y' for all on.");
}

void loop() {
  // put your main code here, to run repeatedly:

  if (Serial.available()) {
    char ch = Serial.read();
    if (ch >= '1' && ch <= '8') {
      int led = ch - '1';  // This subtracts two characters together and their result turns them into
                           // an integer, allowing the entered character to be used as a number to identify
                           // the LED. for example: char '8' - char '1' = int 7. Happens as its comparing
                           // ASCII values, and works for anything arithmetic like =, <=, +, -, etc.
      if (array[led] == 0)
      {
        bitSet(leds, led);
        updateShiftRegister();
        Serial.print("Turned on LED ");  
        Serial.println(led + 1);         
        array[led] = 1;
      }
      else if (array[led] == 1)
      {
        array[led] = 0;
        leds = 0;
        
        updateShiftRegister();

        for (index = 0; index < 8; index++)
        { 
          if(array[index] == 1)
          {
            bitSet(leds, index);
            updateShiftRegister();
          }
        }
        Serial.print("Turned off LED ");
        Serial.println(led+1);
      }
    }

    if (ch == 'x') {
      
      leds = 0;
      updateShiftRegister();
      Serial.println("Cleared"); 
      for (index = 0; index < 8; index++)  // goes from 0 to 7, corresponding to Q0 through Q7
      {
        array[index] = 0;
      }
    }

    if (ch == 'y') {
      for (index = 0; index < 8; index++)  // goes from 0 to 7, corresponding to Q0 through Q7
      {
        bitSet(leds, index);
        updateShiftRegister();
        array[index] = 1;
      }
      Serial.println("Turned all on.");
    }


  }
}

void updateShiftRegister() {
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, LSBFIRST, leds);  // LSB = least significant bit (rightmost bit)
  digitalWrite(latchPin, HIGH);
}
