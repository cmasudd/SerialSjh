/*
  Lectura de Sensor de Gas NDIR SJH-100 con ESP32

  Este código se comunica con el sensor de gas metano (CH4) SJH-100 a través de 
  comunicación serial para obtener mediciones de concentración de gas, 
  estado del sensor, versión de software y número de serie.

  Autor: Alejandro Rebolledo
  Email: edo@udd.cl
*/

#include <SoftwareSerial.h>

// Define los pines RX y TX para la comunicación con el sensor
// El pin RX del ESP32 se conecta al pin TX del sensor
// El pin TX del ESP32 se conecta al pin RX del sensor
const int SENSOR_RX_PIN = 18;
const int SENSOR_TX_PIN = 19;

// Crea una instancia de SoftwareSerial
SoftwareSerial sensorSerial(SENSOR_RX_PIN, SENSOR_TX_PIN);

// Comando para solicitar la medición de gas al sensor
byte requestMeasurementCmd[] = {0x11, 0x01, 0x01, 0xED};

void setup() {
  // Inicia la comunicación serial con el PC para depuración
  Serial.begin(115200);
  while (!Serial) {
    ; // Espera a que el puerto serie se conecte
  }

  // Inicia la comunicación serial con el sensor
  // El sensor SJH-100 usa una velocidad de 9600 baudios
  sensorSerial.begin(9600);

  Serial.println("Inicializando sensor de gas SJH-100...");

  // Espera a que el sensor se estabilice antes de enviar comandos
  delay(1000);

  // Pide y muestra la versión del software y número de serie
  checkSoftwareVersion();
  checkInstrumentNumber();

  Serial.println("\n--- Iniciando mediciones regulares ---");
}

void checkSoftwareVersion() {
  byte cmd[] = {0x11, 0x01, 0x1E, 0xD0};
  sensorSerial.write(cmd, sizeof(cmd));
  delay(100);

  if (sensorSerial.available() > 0) {
    byte buffer[20]; // Buffer para la respuesta
    int len = sensorSerial.readBytes(buffer, 20);

    if (buffer[0] == 0x16 && buffer[2] == 0x1E) { // ACK y CMD correctos
      Serial.print("Version del Software: ");
      for (int i = 3; i < len - 1; i++) { // Los datos ASCII empiezan en el byte 3
        Serial.print((char)buffer[i]);
      }
      Serial.println();
    }
  }
   while(sensorSerial.available()){ sensorSerial.read(); } // Limpiar buffer
}

void checkInstrumentNumber() {
  byte cmd[] = {0x11, 0x01, 0x1F, 0xCF};
  sensorSerial.write(cmd, sizeof(cmd));
  delay(100);

  if (sensorSerial.available() > 0) {
    byte buffer[15]; // La respuesta tiene 15 bytes
    int len = sensorSerial.readBytes(buffer, 15);

    if (buffer[0] == 0x16 && buffer[2] == 0x1F) { // ACK y CMD correctos
      Serial.print("Numero de Instrumento: ");
      for (int i = 3; i < len - 1; i+=2) { // Los datos son 5 enteros de 2 bytes
        int num = buffer[i] * 256 + buffer[i+1];
        Serial.print(num);
      }
      Serial.println();
    }
  }
   while(sensorSerial.available()){ sensorSerial.read(); } // Limpiar buffer
}


void loop() {
  // Envía el comando para solicitar una medición
  sensorSerial.write(requestMeasurementCmd, sizeof(requestMeasurementCmd));
  Serial.println("Comando de medicion enviado.");

  // Espera un poco para que el sensor responda
  delay(100);

  // El sensor debe responder con 8 bytes
  if (sensorSerial.available() >= 8) {
    byte response[8];
    sensorSerial.readBytes(response, 8);

    Serial.print("Respuesta recibida (HEX): ");
    for (int i = 0; i < 8; i++) {
      Serial.print(response[i], HEX);
      Serial.print(" ");
    }
    Serial.println();

    // --- Verificación del Checksum ---
    byte checksum = 0;
    for (int i = 0; i < 7; i++) {
      checksum += response[i];
    }
    checksum = 0x100 - checksum;

    if (response[7] == checksum) {
      Serial.println("Checksum OK.");

      // --- Cálculo de la concentración ---
      // La respuesta para el comando 0x01 es:
      // [0]: ACK (0x16)
      // [1]: Length (0x05)
      // [2]: CMD (0x01)
      // [3]: DF1 (High byte)
      // [4]: DF2 (Low byte)
      // [5]: ST1 (Status 1)
      // [6]: ST2 (Status 2)
      // [7]: CS (Checksum)

      if (response[0] == 0x16 && response[2] == 0x01) {
        int highByte = response[3];
        int lowByte = response[4];
        
        // Según la documentación, la fórmula es (DF1*256 + DF2) / 100
        float concentration = (highByte * 256 + lowByte) / 100.0;

        Serial.print("Concentracion de Metano (CH4): ");
        Serial.print(concentration);
        Serial.println(" %Vol");

        // --- Decodificación del byte de estado (ST1) ---
        printStatus(response[5]);

      } else {
        Serial.println("La respuesta no corresponde al comando de medicion.");
      }
    } else {
      Serial.println("Error de Checksum. Datos corruptos.");
      Serial.print("Checksum calculado: ");
      Serial.print(checksum, HEX);
      Serial.print(", Checksum recibido: ");
      Serial.println(response[7], HEX);
    }
  } else {
    Serial.println("No se recibio respuesta del sensor.");
    // Limpia el buffer por si hay datos basura
    while(sensorSerial.available()){
      sensorSerial.read();
    }
  }

  // Espera 5 segundos antes de la próxima lectura
  delay(5000);
}

void printStatus(byte statusByte) {
  Serial.println("--- Estado del Sensor (ST1) ---");
  if (statusByte & 0b00000001) Serial.println("Estado: Calentando (Warming Up)");
  else Serial.println("Estado: Listo (Ready)");

  if (statusByte & 0b00000010) Serial.println("Alerta: Mal funcionamiento (Malfunction)");
  
  if (statusByte & 0b00000100) Serial.println("Alerta: Medición fuera de rango (Outrange)");

  if (statusByte & 0b00010000) Serial.println("Calibracion: No calibrado");
  else Serial.println("Calibracion: Calibrado");

  if (statusByte & 0b00100000) Serial.println("Alerta: Humedad alta");

  if (statusByte & 0b01000000) Serial.println("Alerta: Valor de referencia fuera de límite");

  if (statusByte & 0b10000000) Serial.println("Alerta: Valor de medición fuera de límite");
  Serial.println("---------------------------------");
}
