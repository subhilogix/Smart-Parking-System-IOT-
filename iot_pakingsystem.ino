#define BLYNK_TEMPLATE_ID "TMPL3HLTPIi9p"
#define BLYNK_TEMPLATE_NAME "Smart Parking System" 
#include <ESP8266WiFi.h> 
#include <BlynkSimpleEsp8266.h> 
#define BLYNK_AUTH_TOKEN "01980UtL6lt_EWbowRevSBOPFpfTGh_o" 
char auth[] = "01980UtL6lt_EWbowRevSBOPFpfTGh_o"; 
char ssid[] = "SSN"; 
char pass[] = "Ssn1!Som2@Sase3#"; 
// IR Sensor Pins 
#define SLOT1 D5 
#define SLOT2 D6 
#define SLOT3 D7 
#define SLOT4 D1 
#define ENTRY_SENSOR D0 
#define EXIT_SENSOR D2 
// Built-in LED for local blink 
#define LED_PIN LED_BUILTIN 
int slotStatus[4] = {1, 1, 1, 1}; 
int availableSlots = 4; 
unsigned long lastEntryTrigger = 0; 
unsigned long lastExitTrigger = 0; 
String gateStatus = ""; 
unsigned long gateStatusTimer = 0; 
void setup() { 
  Serial.begin(9600); 
  Blynk.begin(auth, ssid, pass); 
  // Sensor pin setup 
  pinMode(SLOT1, INPUT); 
  pinMode(SLOT2, INPUT); 
  pinMode(SLOT3, INPUT); 
  pinMode(SLOT4, INPUT); 
 pinMode(ENTRY_SENSOR, INPUT); 
  pinMode(EXIT_SENSOR, INPUT); 
  pinMode(LED_PIN, OUTPUT); 
  Serial.println("Smart Parking System Started"); 
} 
void loop() { 
  Blynk.run(); 
  // Read all slot sensors 
  slotStatus[0] = digitalRead(SLOT1); 
  slotStatus[1] = digitalRead(SLOT2); 
  slotStatus[2] = digitalRead(SLOT3); 
  slotStatus[3] = digitalRead(SLOT4); 
  availableSlots = 0; 
  for (int i = 0; i < 4; i++) { 
    String message; 
    int ledPin = V1 + i;     // V1 to V4: LED widgets 
    int textPin = V5 + i;    // V5 to V8: Slot status text 
    if (slotStatus[i] == HIGH) {  // Slot is free 
      message = "Available"; 
      availableSlots++; 
      Blynk.virtualWrite(ledPin, 255); // LED ON (green) 
    } else {  // Slot is occupied 
      message = "Occupied"; 
      Blynk.virtualWrite(ledPin, 0); // LED OFF (red) 
    } 
    Blynk.virtualWrite(textPin, message); 
  } 
  // Show available slots 
  Blynk.virtualWrite(V9, availableSlots); 
  // Entry sensor logic 
  if (digitalRead(ENTRY_SENSOR) == LOW && millis() - lastEntryTrigger > 5000) { 
    lastEntryTrigger = millis(); 
    gateStatus = (availableSlots > 0) 
      ? "Vehicle at Entry: Slot Available" 
      : "Vehicle at Entry: Parking Full"; 
    Serial.println(gateStatus); 
    Blynk.virtualWrite(V10, gateStatus); 
    gateStatusTimer = millis(); 
  } 
  // Exit sensor logic 
  if (digitalRead(EXIT_SENSOR) == LOW && millis() - lastExitTrigger > 5000) { 
    lastExitTrigger = millis(); 
    gateStatus = "Vehicle at Exit"; 
    Serial.println(gateStatus); 
    Blynk.virtualWrite(V10, gateStatus); 
    gateStatusTimer = millis(); 
  } 
  // Clear gate status after 3 seconds 
  if (millis() - gateStatusTimer > 3000 && gateStatus != "") { 
    Blynk.virtualWrite(V10, ""); 
    gateStatus = ""; 
  } 
  delay(1000); // Delay for stability 
} 