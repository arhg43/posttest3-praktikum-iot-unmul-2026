#include <WiFi.h>            // library WiFi
#include <PubSubClient.h>   // library MQTT
#include <ESP32Servo.h>     // library servo

// ================= WIFI =================
const char* ssid = "POCO F7";        // nama WiFi
const char* password = "12345678";   // password WiFi

// ================= MQTT =================
const char* mqtt_server = "broker.emqx.io"; // alamat broker MQTT

// ================= PIN =================
#define WATER_SENSOR 34   // pin sensor air
#define BUZZER 17         // pin buzzer
#define SERVO_PIN 26      // pin servo

WiFiClient espClient;          // objek WiFi client
PubSubClient client(espClient); // objek MQTT client
Servo servo;                   // objek servo

// ================= VAR =================
bool modeAuto = true;          // mode awal AUTO
bool buzzerManual = false;     // kontrol buzzer manual
int servoManual = 0;           // posisi servo manual

// ===== BLINK BUZZER =====
unsigned long previousMillis = 0; // simpan waktu sebelumnya
const long interval = 300;        // interval kedip buzzer (ms)
bool buzzerBlinkState = false;    // status ON/OFF buzzer

// ================= WIFI =================
void setup_wifi() {
  Serial.begin(115200);           // mulai serial monitor
  WiFi.begin(ssid, password);     // mulai koneksi WiFi

  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) { // tunggu sampai terhubung
    delay(500);                            // delay 0.5 detik
    Serial.print(".");                     // tampilkan titik
  }
  Serial.println("\nWiFi Connected");     // jika sudah connect
}

// ================= CALLBACK =================
void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";           // buat string kosong

  for (int i = 0; i < length; i++) {
    message += (char)payload[i]; // ubah data MQTT jadi string
  }

  message.trim();                // hapus spasi
  message.toUpperCase();         // ubah ke huruf besar

  Serial.println("\n=== MQTT MASUK ===");
  Serial.print("Topic: "); Serial.println(topic);   // tampilkan topic
  Serial.print("Msg  : "); Serial.println(message); // tampilkan pesan

  if (strcmp(topic, "ari/posttest3/control") == 0) { // cek topic

    // ===== MODE AUTO =====
    if (message.indexOf("AUTO") >= 0) { // jika pesan AUTO
      modeAuto = true;                 // ubah ke mode AUTO

      Serial.println("\n========== MODE BERUBAH ==========");
      Serial.println("Mode sekarang : AUTO");
      Serial.println("Servo dikontrol otomatis oleh sensor");
      Serial.println("=================================");

      client.publish("ari/posttest3/mode", "AUTO"); // kirim status
      return; // keluar dari fungsi
    }

    // ===== MODE MANUAL =====
    if (message.indexOf("MANUAL") >= 0) { // jika pesan MANUAL
      modeAuto = false;                  // ubah ke MANUAL

      Serial.println("\n========== MODE BERUBAH ==========");
      Serial.println("Mode sekarang : MANUAL");
      Serial.println("Servo & buzzer dikontrol dari aplikasi");
      Serial.println("=================================");

      client.publish("ari/posttest3/mode", "MANUAL"); // kirim status
      return;
    }

    // ===== CONTROL MANUAL =====
    if (!modeAuto) { // hanya jalan kalau mode MANUAL
      if (message == "SERVO_0") servoManual = 0;       // servo 0°
      else if (message == "SERVO_90") servoManual = 90; // servo 90°
      else if (message == "SERVO_180") servoManual = 180; // servo 180°
      else if (message == "BUZZER_ON") buzzerManual = true; // buzzer ON
      else if (message == "BUZZER_OFF") buzzerManual = false; // buzzer OFF
    }
  }
}

// ================= MQTT =================
void reconnect() {
  while (!client.connected()) {      // jika belum connect MQTT
    Serial.print("Connecting MQTT...");

    if (client.connect("posttest3-01")) { // coba connect
      Serial.println("Connected");

      client.subscribe("ari/posttest3/control"); // subscribe topic

      client.publish("ari/posttest3/mode", modeAuto ? "AUTO" : "MANUAL"); // kirim mode

    } else {
      Serial.println("Retry...");
      delay(2000); // coba lagi setelah 2 detik
    }
  }
}

// ================= STATUS =================
String getStatus(int v) {
  if (v <= 800) return "AMAN";        // air rendah
  else if (v <= 1500) return "WASPADA"; // air sedang
  else return "BAHAYA";               // air tinggi
}

// ================= SETUP =================
void setup() {
  setup_wifi();                        // konek WiFi
  client.setServer(mqtt_server, 1883); // set broker MQTT
  client.setCallback(callback);        // set fungsi callback

  pinMode(BUZZER, OUTPUT);             // buzzer sebagai output

  servo.setPeriodHertz(50);            // set frekuensi servo
  servo.attach(SERVO_PIN, 500, 2400);  // hubungkan servo ke pin
}

// ================= LOOP =================
void loop() {
  if (!client.connected()) reconnect(); // pastikan MQTT terhubung
  client.loop();                        // jalankan MQTT

  int air = analogRead(WATER_SENSOR);   // baca sensor air
  String status = getStatus(air);       // tentukan status

  int servoPos;       // variabel posisi servo
  bool buzzerActive; // status buzzer

  // ===== MODE AUTO =====
  if (modeAuto) {
    if (status == "AMAN") {
      servoPos = 0;        // servo 0°
      buzzerActive = false; // buzzer mati
    } else if (status == "WASPADA") {
      servoPos = 90;       // servo 90°
      buzzerActive = false; // buzzer mati
    } else {
      servoPos = 180;      // servo 180°
      buzzerActive = true; // buzzer nyala
    }
  }

  // ===== MODE MANUAL =====
  else {
    servoPos = servoManual;   // ambil dari MQTT
    buzzerActive = buzzerManual; // ambil dari MQTT
  }

  servo.write(servoPos); // gerakkan servo

  // ===== BUZZER BLINK =====
  if (buzzerActive) {
    unsigned long currentMillis = millis(); // ambil waktu sekarang

    if (currentMillis - previousMillis >= interval) { // cek interval
      previousMillis = currentMillis; // update waktu
      buzzerBlinkState = !buzzerBlinkState; // ubah ON/OFF
      digitalWrite(BUZZER, buzzerBlinkState); // nyalakan buzzer
    }
  } else {
    digitalWrite(BUZZER, LOW); // matikan buzzer
    buzzerBlinkState = false;
  }

  // ===== PUBLISH MQTT =====
  client.publish("ari/posttest3/levelair", String(air).c_str()); // kirim nilai air
  client.publish("ari/posttest3/statuslevel", status.c_str());   // kirim status
  client.publish("ari/posttest3/servo", String(servoPos).c_str()); // kirim posisi servo
  client.publish("ari/posttest3/buzzer", buzzerActive ? "ON" : "OFF"); // kirim buzzer
  client.publish("ari/posttest3/mode", modeAuto ? "AUTO" : "MANUAL"); // kirim mode

  // ===== SERIAL MONITOR =====
  Serial.println("======================================");
  Serial.print("Mode: ");
  Serial.print(modeAuto ? "AUTO" : "MANUAL"); // tampilkan mode

  Serial.print(" | Level Air: ");
  Serial.print(air); // tampilkan nilai sensor

  Serial.print(" | Status: ");
  Serial.print(status); // tampilkan status

  Serial.print(" | Servo: ");
  Serial.print(servoPos);
  Serial.print("°");

  Serial.print(" | Buzzer: ");
  Serial.println(buzzerActive ? "KEDIP" : "OFF"); // tampilkan buzzer

  delay(1000); // delay 1 detik
}