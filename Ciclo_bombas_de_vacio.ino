const int buttonPin1 = 4;
const int buttonPin2 = 5;
const int ledPin1 = 2;
const int ledPin2 = 3;

unsigned long tiempoInicio = 0;
unsigned long tiempoTranscurrido = 0;
bool procesoActivo = false;
int etapa = 0;

void setup() {
  pinMode(buttonPin1, INPUT_PULLUP);
  pinMode(buttonPin2, INPUT_PULLUP);
  digitalWrite(ledPin1, HIGH);
  digitalWrite(ledPin2, HIGH);
  pinMode(ledPin1, OUTPUT);
  pinMode(ledPin2, OUTPUT);
}

void loop() {
  if (digitalRead(buttonPin1) == LOW && !procesoActivo) {
    delay(50); 
    procesoActivo = true;
    etapa = 1;
    tiempoInicio = millis();
    digitalWrite(ledPin1, LOW);
  }

  
  if (digitalRead(buttonPin2) == LOW && etapa == 1) {
    delay(50); 
    tiempoTranscurrido = millis() - tiempoInicio; 
    digitalWrite(ledPin1, HIGH);
    digitalWrite(ledPin2, LOW); 
    
    tiempoInicio = millis(); 
    etapa = 2;
  }

  if (procesoActivo) {
    unsigned long actual = millis();
    if (etapa == 1 && (actual - tiempoInicio >= 5000)) {
      digitalWrite(ledPin1, HIGH); 
      digitalWrite(ledPin2, LOW);   
      tiempoTranscurrido = 5000; 
      tiempoInicio = actual;
      etapa = 2;
    }
    
    if (etapa == 2 && (actual - tiempoInicio >= tiempoTranscurrido)) {
      digitalWrite(ledPin2, HIGH); 
      procesoActivo = false;
      etapa = 0;
    }
  }
}