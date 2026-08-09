#include<Keypad.h>
#include<Servo.h>
#include<LiquidCrystal_I2C.h>

Servo S1;
LiquidCrystal_I2C lcd(0x20, 16, 2);

const int pin_Size = 4;
const int pin = pin_Size + 1;
char password[pin] = "12AB";
char Entered_pin[pin];

const byte rows = 4;
const byte cols = 4;
byte row_pins[rows] = {12, 11, 9, 8};
byte col_pins[cols] = {7, 6, 5, 4};

char keys[rows][cols] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

Keypad k = Keypad(makeKeymap(keys), row_pins, col_pins, rows, cols);
  
int Red = 3;
int green = 2;
int i = 0;

int lock_status = 1;

void setup()
{
  Serial.begin(9600);
  S1.attach(10);
  lcd.init();
  lcd.backlight();
  
  pinMode(Red, OUTPUT);
  pinMode(green, OUTPUT);
  
  // Initial lock state
  digitalWrite(Red, HIGH);
  digitalWrite(green, LOW);
  S1.write(0); 
  
  lcd.setCursor(4, 0);
  lcd.print("Welcome!");
  delay(2000);
  lcd.setCursor(1, 0);
  lcd.print("Door is Locked");
  delay(2000);
  
  // Setup the screen for the first pin entry
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter Pin:");
}

void loop()
{
  if(lock_status == 1){
    UnLock_activate();
  }
  else if(lock_status == 0){
    // Continuously check for keypad input to lock the door
    char lock_key = k.getKey();
    
    if (lock_key == '*') {
      lock_status = 1;
      
      // Lock the door
      S1.write(0); 
      digitalWrite(Red, HIGH);
      digitalWrite(green, LOW);
      
      lcd.clear();
      lcd.setCursor(1, 0);
      lcd.print("Door is Locked");
      delay(2000);
      
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Enter Pin:");
    }
  }
}

void UnLock_activate(){
  char x = k.getKey();
  
  if(x){
    Entered_pin[i] = x;
    lcd.setCursor(i, 1);
    lcd.print("*");
    i++;
    
    if(i == pin_Size){
      // 1. ADD NULL TERMINATOR for strcmp to work correctly
      Entered_pin[i] = '\0'; 
      delay(500); // Brief pause to let user see the final '*'
      
      if(strcmp(Entered_pin, password) == 0)
      {
        digitalWrite(Red, LOW);
        digitalWrite(green, HIGH);
        
        // 2. UNLOCK THE SERVO
        S1.write(90); 
        
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Door Unlocked");
        delay(2000);
        
        // Setup screen for locking
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Enter * to Lock");
        
        i = 0;
        lock_status = 0;
      }
      else
      {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Wrong Pin");
        delay(2000);
        
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Enter Pin:");
        
        i = 0;
        // Keep lock_status at 1
      }
    }
  }
}
