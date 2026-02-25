// Librerías necesarias para BLE en ESP32
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// =============================================
// CONFIGURACIÓN GENERAL
// =============================================

// UUID del servicio BLE (identificador único)
#define SERVICE_UUID        "12345678-1234-1234-1234-1234567890ab"

// UUID de la característica BLE (por donde se reciben datos)
#define CHARACTERISTIC_UUID "abcd1234-5678-1234-5678-abcdef123456"

// Pin donde está conectado el relé
#define rele 26

// =============================================
// VARIABLES GLOBALES
// =============================================

// Punteros para manejar el servidor y característica BLE
BLEServer* pServer = NULL;
BLECharacteristic* pCharacteristic = NULL;

// Variable que indica si hay un dispositivo conectado
bool dispositivoConectado = false;

// Variable que guarda el estado actual del relé
// false = apagado
// true  = encendido
bool estadoRele = false;


// =============================================
// CLASE: CALLBACKS DEL SERVIDOR BLE
// Se ejecuta cuando un dispositivo se conecta
// o se desconecta del ESP32
// =============================================
class ServerCallbacks : public BLEServerCallbacks {

  // Se ejecuta cuando un dispositivo se conecta
  void onConnect(BLEServer* pServer) {
    dispositivoConectado = true;
    Serial.println("✅ Dispositivo conectado");
  }

  // Se ejecuta cuando un dispositivo se desconecta
  void onDisconnect(BLEServer* pServer) {
    dispositivoConectado = false;
    Serial.println("❌ Dispositivo desconectado");

    // Reinicia la publicidad para permitir nueva conexión
    delay(500);
    BLEDevice::startAdvertising();
    Serial.println("📡 Esperando conexión...");
  }
};


// =============================================
// CLASE: CALLBACKS PARA RECIBIR DATOS
// Se ejecuta cuando la app envía información
// =============================================
class DatosCallbacks : public BLECharacteristicCallbacks {

  void onWrite(BLECharacteristic *pCharacteristic) {

    // Obtener el valor recibido desde la app
    String valor = pCharacteristic->getValue().c_str();

    // Eliminar espacios y saltos de línea
    valor.trim();

    // Convertir a mayúsculas para evitar errores
    valor.toUpperCase();

    Serial.println("\n=== COMANDO RECIBIDO ===");
    Serial.print("Valor: ");
    Serial.println(valor);

    // =============================
    // COMPARACIÓN DE COMANDOS
    // =============================

    // Si el comando es ON o 1 → Encender relé
    if (valor == "ON" || valor == "1") {

      digitalWrite(rele, LOW);   // Activo en LOW
      estadoRele = true;

      Serial.println("RELÉ ENCENDIDO");
    }

    // Si el comando es OFF o 0 → Apagar relé
    else if (valor == "OFF" || valor == "0") {

      digitalWrite(rele, HIGH);  // Apagado
      estadoRele = false;

      Serial.println("RELÉ APAGADO");
    }

    // Si el comando no coincide con ninguno
    else {
      Serial.println("Comando no reconocido");
    }

    Serial.println("------------------------");
  }
};


// =============================================
// FUNCIÓN SETUP
// Se ejecuta una sola vez al iniciar el ESP32
// =============================================
void setup() {

  // Inicializa el monitor serial
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=== INICIANDO ESP32 CONTROL RELÉ BLE ===");

  // Configura el pin del relé como salida
  pinMode(rele, OUTPUT);

  // Se inicia apagado (porque es activo en LOW)
  digitalWrite(rele, HIGH);

  // Inicializa el dispositivo BLE con nombre visible
  BLEDevice::init("ESP32_RELE");

  // Crear servidor BLE
  pServer = BLEDevice::createServer();

  // Asignar callbacks del servidor
  pServer->setCallbacks(new ServerCallbacks());

  // Crear servicio BLE
  BLEService *pService = pServer->createService(SERVICE_UUID);

  // Crear característica BLE con permiso de escritura
  pCharacteristic = pService->createCharacteristic(
                      CHARACTERISTIC_UUID,
                      BLECharacteristic::PROPERTY_WRITE_NR
                    );

  // Agregar descriptor (necesario para algunas apps)
  pCharacteristic->addDescriptor(new BLE2902());

  // Asignar callback para recibir datos
  pCharacteristic->setCallbacks(new DatosCallbacks());

  // Iniciar servicio
  pService->start();

  // Configurar publicidad BLE
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);

  // Iniciar publicidad
  BLEDevice::startAdvertising();

  Serial.println("✅ BLE iniciado correctamente");
  Serial.println("📡 ESP32_RELE listo para conectar");
}


// =============================================
// FUNCIÓN LOOP
// Se ejecuta repetidamente
// En este caso no es necesaria lógica adicional
// =============================================
void loop() {
  delay(10);
}