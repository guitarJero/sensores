const int sensorPin = A0;

// !!! REEMPLAZA ESTOS VALORES CON TUS LECTURAS REALES ANOTADAS !!!
float V_limpio = 4.20; // Voltaje del Punto A (Agua pura)
float V_medio  = 3.30; // Voltaje del Punto B (Mezcla ligera)
float V_turbio = 2.70; // Voltaje del Punto C (Mezcla concentrada)

void setup() {
  Serial.begin(9600);
}

void loop() {
  int sensorValue = analogRead(sensorPin);
  float voltage = sensorValue * (5.0 / 1023.0);
  float ntu = 0.0;
  
  if (voltage >= V_limpio) {
    ntu = 0.0;
  } 
  else if (voltage <= V_turbio) {
    ntu = 1000.0; // Límite de turbidez máxima casera
  } 
  // Tramo de agua clara a media
  else if (voltage >= V_medio) {
    ntu = (V_limpio - voltage) * (400.0 / (V_limpio - V_medio));
  } 
  // Tramo de agua media a muy turbia
  else {
    ntu = 400.0 + (V_medio - voltage) * (600.0 / (V_medio - V_turbio));
  }

  Serial.print("Voltaje: "); Serial.print(voltage);
  Serial.print(" V | Turbidez: "); Serial.print(ntu);
  Serial.println(" NTU");
  
  delay(1000);
}
