#define Calibracion

#define pir 12
#define boton 13
#define luz A0 

#define led_r  6
#define led_g 5
#define led_b 3

int modoActual = 1;
bool estadoAnteriorBoton = HIGH;

void setup() 
{
  pinMode(pir, INPUT);
  pinMode(boton, INPUT_PULLUP);
  pinMode(luz, INPUT);
  
  pinMode(led_r, OUTPUT);
  pinMode(led_g, OUTPUT);
  pinMode(led_b, OUTPUT);
  
  #ifdef Calibracion
    Serial.begin(9600);
    Serial.println("Calibracion");
  #endif
}

void loop() 
{
  bool lecturaBoton = digitalRead(boton);
  
  if (lecturaBoton == LOW && estadoAnteriorBoton == HIGH) 
  {
    delay(50);
    if (digitalRead(boton) == LOW) 
    {
      if (modoActual == 1) 
      {
        modoActual = 2;
      } else 
      {
        modoActual = 1;
      }
      
      #ifdef Calibracion
        Serial.print(" Cambio a modo: ");
        Serial.println(modoActual);
      #endif
     }
  }
  estadoAnteriorBoton = lecturaBoton;
  
  bool hayMovimiento = digitalRead(pir);
  int lecturaLDR = analogRead(luz);
  int porcentajeLuz  = map(lecturaLDR, 1022, 713, 0, 100);
  porcentajeLuz  = constrain(porcentajeLuz, 0, 100);
  
  if (modoActual == 1) {

    if (hayMovimiento && porcentajeLuz < 30)
    {
      analogWrite(led_r, 255);
      analogWrite(led_g, 255);
      analogWrite(led_b, 255);
    } else if (hayMovimiento && porcentajeLuz >= 30)
    {
      analogWrite(led_r, 0);
      analogWrite(led_g, 255);
      analogWrite(led_b, 0);
    } else 
    {
      analogWrite(led_r, 0);
      analogWrite(led_g, 0);
      analogWrite(led_b, 0);
    }
    
    #ifdef Calibracion
      Serial.print("Modo 1 PIR: ");
     if (hayMovimiento) {
        Serial.print("Detectado");
      } else 
      {
        Serial.print("Inactivo");
      }
      Serial.print(" | Crudo: ");
      Serial.print(lecturaLDR);
      Serial.print(" | Luz: ");
      Serial.print(porcentajeLuz);
      Serial.println("%");
      delay(300);
    #endif
    
    } else
    {

    if (hayMovimiento) 
    {
      analogWrite(led_r, 255);
      analogWrite(led_g, 0);
      analogWrite(led_b, 0);
      delay(100);
      
      analogWrite(led_r, 0);
      analogWrite(led_g, 0);
      analogWrite(led_b, 0);
      delay(100);
    } else
    {
      int brilloAzul = map(porcentajeLuz, 0, 100, 255, 0);
      analogWrite(led_r, 0);
      analogWrite(led_g, 0);
      analogWrite(led_b, brilloAzul);
      
      }
  }
}