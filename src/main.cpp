#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

const int LEDM = 13;
const int LEDH = 12;


LiquidCrystal_I2C lcd(0x27, 16, 2);


int penjumlahan(int a, int b){
  return a + b;
}

int pengurangan(int a, int b){
  return a - b;
}

int perkalian(int a, int b){
  return a * b;
}

int pembagian(int a, int b){
  if(b != 0){
    return a/b;
  }
  return 0;
}

void resetCalc(){
    lcd.clear();
    lcd.setCursor(0, 0);
}


void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(LEDM, OUTPUT);
  pinMode(LEDH, OUTPUT);

  lcd.print("Masukkan Angka:");
}

void loop() {
  if(Serial.available() == 0){
    digitalWrite(LEDM, HIGH);
    digitalWrite(LEDH, LOW);
    return;
  }
  if(Serial.available() > 0){
    String data = Serial.readString();
    data.trim();

    int a = data.substring(0,1).toInt();
    char op = data.charAt(1);
    int b = data.substring(2).toInt();

    if(op == '+'){
      resetCalc();
      lcd.print("Hasil  :");
      lcd.setCursor(0, 1);
      lcd.print(penjumlahan(a, b));
      digitalWrite(LEDM, LOW);
      digitalWrite(LEDH, HIGH);
    }
    else if (op == '-'){
      resetCalc();
      lcd.print("Hasil  :");
      lcd.setCursor(0, 1);
      lcd.print(pengurangan(a, b));
      digitalWrite(LEDM, LOW);
      digitalWrite(LEDH, HIGH);
    }
    else if(op == '*'){
      resetCalc();
      lcd.print("Hasil  :");
      lcd.setCursor(0, 1);
      lcd.print(perkalian(a, b));
      digitalWrite(LEDM, LOW);
      digitalWrite(LEDH, HIGH);
    }
    else if(op == '/'){
      resetCalc();
      lcd.print("Hasil  :");
      lcd.setCursor(0, 1);
      if(b != 0){
        lcd.print(pembagian(a, b));
        digitalWrite(LEDM, LOW);
        digitalWrite(LEDH, HIGH);
      }
      else{
        lcd.print("Error!!");
        digitalWrite(LEDM, LOW);
        digitalWrite(LEDH, HIGH);
      }
    }
    else{
      resetCalc();
      digitalWrite(LEDM, HIGH);
      digitalWrite(LEDH, LOW);
      lcd.print("Salah Masukkan Karakter");
    }
  }   
}
