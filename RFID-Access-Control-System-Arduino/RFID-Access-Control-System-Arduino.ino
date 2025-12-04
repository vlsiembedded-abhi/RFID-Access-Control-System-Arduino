// Simple RFID access: green LED + short beep for authorized,
// red LED + long beep for unauthorized.
// Libraries required: MFRC522

#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN    9   // MFRC522 RST
#define SS_PIN     10  // MFRC522 SDA (SS)

#define BUZZER_PIN 6   // Active buzzer (or passive — code handles both)
#define GREEN_PIN  7   // Authorized indicator
#define RED_PIN    8   // Unauthorized indicator

MFRC522 mfrc522(SS_PIN, RST_PIN);

// --- Put your UIDs (hex, uppercase, no spaces) here ---
const char* authorizedUIDs[] = {
  "4D065006"   // example - replace with your tag(s)
};
const int AUTH_COUNT = sizeof(authorizedUIDs)/sizeof(authorizedUIDs[0]);

const char* knownCardUIDs[] = {
  "FA692B06"   // example of a specific card you want to flag as "wrong card"
};
const int KNOWN_CARD_COUNT = sizeof(knownCardUIDs)/sizeof(knownCardUIDs[0]);

void setup() {
  Serial.begin(115200);
  while (!Serial); // wait for Serial if needed
  Serial.println("RFID Simple Access (LED + Buzzer)");

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(RED_PIN, OUTPUT);

  // Ensure outputs are off
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(RED_PIN, LOW);

  SPI.begin();
  mfrc522.PCD_Init();
  Serial.println("Scan a tag...");
}

String uidToString(MFRC522::Uid &uid) {
  String s = "";
  for (byte i = 0; i < uid.size; i++) {
    if (uid.uidByte[i] < 0x10) s += "0";
    s += String(uid.uidByte[i], HEX);
  }
  s.toUpperCase();
  return s;
}

bool isAuthorized(const String &u) {
  for (int i = 0; i < AUTH_COUNT; i++) {
    if (u == String(authorizedUIDs[i])) return true;
  }
  return false;
}

bool isKnownCard(const String &u) {
  for (int i = 0; i < KNOWN_CARD_COUNT; i++) {
    if (u == String(knownCardUIDs[i])) return true;
  }
  return false;
}

void beepActive(int onMillis) {
  // For active buzzer: HIGH -> ON
  digitalWrite(BUZZER_PIN, HIGH);
  delay(onMillis);
  digitalWrite(BUZZER_PIN, LOW);
}

void beepPassive(int freq, int duration) {
  // For passive buzzer (if you use one), uncomment tone() usage.
  tone(BUZZER_PIN, freq, duration);
}

void indicateAuthorized() {
  // Green on, short beep
  digitalWrite(GREEN_PIN, HIGH);
  beepActive(120);        // active buzzer beep 120 ms
  delay(200);
  digitalWrite(GREEN_PIN, LOW);
}

void indicateUnauthorized() {
  // Red on, longer beep
  digitalWrite(RED_PIN, HIGH);
  beepActive(350);        // active buzzer beep 350 ms
  delay(200);
  digitalWrite(RED_PIN, LOW);
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) {
    delay(40);
    return;
  }
  if (!mfrc522.PICC_ReadCardSerial()) {
    delay(40);
    return;
  }

  String uidStr = uidToString(mfrc522.uid);
  Serial.print("UID: ");
  Serial.println(uidStr);

  if (isAuthorized(uidStr)) {
    Serial.println("-> PRESENT (authorized)");
    indicateAuthorized();
  } else if (isKnownCard(uidStr)) {
    Serial.println("-> WRONG CARD - NO ENTRY");
    indicateUnauthorized();
  } else {
    Serial.println("-> UNKNOWN CARD - NO ENTRY");
    indicateUnauthorized();
  }

  // stop communication and small debounce
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  delay(700); // avoid duplicate reads
}
