# posttest3-praktikum-iot-unmul-2026
posttest3-praktikum-iot-unmul-2026

# Nama Kelompok:
Kelompok 9
# Anggota:
1.	Ari Fullah (2309106085)
2.	Fathir Januarta (2309106057)
3.	Muhamad Rayhan AT (23091006050)

# Judul studi kasus

Sistem Monitoring dan Kontrol Ketinggian Air Berbasis IoT Menggunakan ESP32, MQTT, Servo, dan Buzzer Berbasis Kodular

# Deskripsi

Sistem ini dirancang untuk melakukan monitoring ketinggian air secara real-time menggunakan sensor analog yang terhubung dengan ESP32. Data ketinggian air dikirim ke platform IoT menggunakan protokol MQTT melalui broker.

Sistem memiliki dua mode, yaitu mode otomatis (AUTO) dan mode manual (MANUAL).

Pada mode otomatis, sistem akan mengontrol servo dan buzzer berdasarkan nilai ketinggian air:

Nilai ≤ 800 → Status AMAN, servo pada posisi 0°, buzzer mati
Nilai 801–1500 → Status WASPADA, servo pada posisi 90°, buzzer mati
Nilai > 1500 → Status BAHAYA, servo pada posisi 180°, buzzer berkedip

Pada mode manual, pengguna dapat mengontrol servo (0°, 90°, 180°) dan buzzer (ON/OFF) melalui aplikasi IoT dengan mengirimkan perintah melalui MQTT.

Sistem ini memungkinkan monitoring dan kontrol jarak jauh sehingga meningkatkan efisiensi dan keamanan dalam pengelolaan ketinggian air, seperti pada bendungan atau tangki air.

# Pembagian Tugas
- Ari Fullah: Perancangan Sistem, Pemrograman dan Platform Iot
- Muhamad Rayhan AT: Membuat Board Schematic dan perancangan perangkat
- Fathir Januarta: Perancangan Sistem, Pemrograman 

# Komponen yang Digunakan
1. ESP32
2. Sensor Ketinggian Air (Water Level Sensor / Analog)
3. Servo Motor
4. Buzzer
5. Breadboard
6. Kabel jumper
7. Sumber daya (USB / Type-C)

# Board Schematic
<img width="983" height="860" alt="image" src="https://github.com/user-attachments/assets/b0ee884d-162b-43ec-acfd-7c76dfec4956" />

# Link Video Demo
https://youtu.be/_g11HQbca0w?si=6MQxmMY3nuPkTSKi
