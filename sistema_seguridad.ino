#include <Keypad.h>
#include <Password.h>

// Variables de tiempo
const uint16_t delayFunctionT = 1000, intervalT = 400;
unsigned long previousMillisT = 0;
unsigned long previousMotionMillis = 0;
const unsigned long motionInterval = 2000; // Repetición del mensaje cada 2s

// Estado del sistema
uint8_t passPositionT = 0, speakerStatusT = LOW;
bool alarmStatusT = false, alarmActiveT = false, motionDetectionT = false;

// Pines
const uint8_t colsT = 4, rowsT = 4;
const uint8_t colPinsT[colsT] = {3, 2, 13, 12};
const uint8_t rowPinsT[rowsT] = {7, 6, 5, 4};
const uint8_t pirPinT = 8, speakerPinT = 9, ledRedPinT = 10, ledBluePinT = 11;

const char keysT[rowsT][colsT] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// Objetos
Password passwordT = Password("1105");
Keypad keypad = Keypad(makeKeymap(keysT), rowPinsT, colPinsT, rowsT, colsT);

void setup() {
  Serial.begin(9600);

  pinMode(speakerPinT, OUTPUT);
  pinMode(ledRedPinT, OUTPUT);
  pinMode(ledBluePinT, OUTPUT);
  pinMode(pirPinT, INPUT);

  digitalWrite(ledBluePinT, HIGH); // LED azul encendido al inicio
  digitalWrite(ledRedPinT, LOW);

  Serial.println("Sistema de seguridad iniciado");
  Serial.println("Proyecto-teos.com");
  delay(1000);

  keypad.addEventListener(keypadEventT);
  blockingMessageT();
}

void loop() {
  keypad.getKey();

  // Verifica movimiento solo si alarma activa
  if (alarmActiveT && digitalRead(pirPinT) == HIGH) {
    motionDetectionT = true;
    digitalWrite(ledRedPinT, HIGH);
    digitalWrite(ledBluePinT, LOW);
  } else if (!alarmActiveT) {
    motionDetectionT = false;
    digitalWrite(ledRedPinT, LOW);
    digitalWrite(ledBluePinT, HIGH);
  } else {
    motionDetectionT = false;
    digitalWrite(ledRedPinT, HIGH);
    digitalWrite(ledBluePinT, LOW);
  }

  // Mensaje repetitivo de movimiento
  if (motionDetectionT && alarmActiveT) {
    unsigned long currentMillis = millis();
    if (currentMillis - previousMotionMillis >= motionInterval) {
      previousMotionMillis = currentMillis;
      Serial.println("Movimiento detectado!");
    }
  }

  // Buzzer
  if (motionDetectionT) digitalWrite(speakerPinT, speakerAlarmT());
}

// Manejo del teclado
void keypadEventT(KeypadEvent keyT) {
  if (keypad.getState() != PRESSED) return;

  if (keyT == '#') checkPasswordT();
  else {
    passwordT.append(keyT);
    passPositionT++;
    Serial.print("*");
  }
}

// Verificación de contraseña
void checkPasswordT() {
  if (passwordT.evaluate()) {
    if (!alarmActiveT && !alarmStatusT) blockedSystemT();
    else unlockSystemT();
  } else incorrectPasswordT();
}

// Contraseña incorrecta
void incorrectPasswordT() {
  passwordT.reset();
  passPositionT = 0;
  digitalWrite(ledBluePinT, HIGH);
  digitalWrite(ledRedPinT, LOW);
  Serial.println("\nClave incorrecta");
  delay(delayFunctionT);
  blockingMessageT();
}

// Activación de alarma (cuenta regresiva)
void blockedSystemT() {
  passwordT.reset();
  passPositionT = 0;
  motionDetectionT = false;

  digitalWrite(ledBluePinT, HIGH); // LED azul durante cuenta regresiva
  digitalWrite(ledRedPinT, LOW);

  Serial.println("\nActivando alarma. Cuenta regresiva:");
  for (uint8_t iT = 10; iT > 0; iT--) {
    Serial.print(iT);
    Serial.println(" segundos");
    delay(delayFunctionT);
  }

  alarmActiveT = true;
  digitalWrite(ledRedPinT, HIGH);
  digitalWrite(ledBluePinT, LOW);
  Serial.println("Sistema activo. Detectando movimiento...");
}

// Desactivación de alarma
void unlockSystemT() {
  alarmStatusT = false;
  alarmActiveT = false;
  motionDetectionT = false;
  passwordT.reset();
  passPositionT = 0;

  digitalWrite(ledRedPinT, LOW);
  digitalWrite(ledBluePinT, HIGH);
  digitalWrite(speakerPinT, LOW);

  Serial.println("Sistema desactivado");
  blockingMessageT();
}

// Mensajes iniciales
void blockingMessageT() {
  Serial.println("Digite su clave para activar el sistema");
}

// Función del buzzer
uint8_t speakerAlarmT() {
  unsigned long currentMillisT = millis();
  if (currentMillisT - previousMillisT >= intervalT) {
    previousMillisT = currentMillisT;
    return speakerStatusT = (speakerStatusT) ? LOW : HIGH;
  }
  return speakerStatusT;
}
