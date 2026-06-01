#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9
MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(115200);
  while (!Serial); // シリアルモニターが開くのを待つ
  SPI.begin();
  mfrc522.PCD_Init();

  Serial.println("--- System Check Start ---");
  mfrc522.PCD_DumpVersionToSerial(); // センサーのバージョンを表示
}

void loop() {
  // 1. カードが磁界に入ったかチェック
  if ( ! mfrc522.PICC_IsNewCardPresent()) {
    return;
  }

  // 2. カードのシリアル番号を読み取れるかチェック
  if ( ! mfrc522.PICC_ReadCardSerial()) {
    // ここで失敗する場合は、接触不良かノイズの可能性が高い
    Serial.println("Tag detected, but failed to read serial...");
    return;
  }

  // 3. IDを16進数で表示
  Serial.print("--- ID DETECTED! --- [ID: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.println(" ]");

  // 4. 読み取りを終了して次の準備
  mfrc522.PICC_HaltA();
  delay(500); 
}