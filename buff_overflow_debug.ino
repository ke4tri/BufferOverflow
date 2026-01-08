#include <Arduino.h>
#include <string.h>

#define SAFE_COPY 0        // 0 = vulnerable, 1 = mitigated
#define BUF_SIZE  8

const int LED1 = 8;
const int LED2 = 9;
const int LED3 = 10;

struct Packet {
  char    buf[BUF_SIZE];
  uint8_t flags;
};

Packet p;

static void printByteBits(uint8_t b) {
  // Print 8 bits, MSB -> LSB
  for (int i = 7; i >= 0; i--) {
    Serial.print((b >> i) & 1);
  }
}

static void dumpPacket(const Packet &pkt) {
  // Dump raw bytes of the struct so you see actual layout in memory
  const uint8_t *raw = (const uint8_t *)&pkt;
  size_t n = sizeof(Packet);

  Serial.print("Packet bytes (");
  Serial.print(n);
  Serial.println("):");

  for (size_t i = 0; i < n; i++) {
    Serial.print("  +");
    Serial.print(i);
    Serial.print(": 0x");
    if (raw[i] < 0x10) Serial.print("0");
    Serial.print(raw[i], HEX);
    Serial.print("  (");
    printByteBits(raw[i]);
    Serial.print(")");

    // annotate which field this byte belongs to
    if (i < BUF_SIZE) Serial.print("  <-- buf[");
    if (i < BUF_SIZE) { Serial.print(i); Serial.print("]"); }
    else if (i == BUF_SIZE) Serial.print("  <-- flags");

    Serial.println();
  }
}

static void setLeds(uint8_t flags) {
  digitalWrite(LED1, (flags & 0x01) != 0);
  digitalWrite(LED2, (flags & 0x02) != 0);
  digitalWrite(LED3, (flags & 0x04) != 0);
}

void setup() {
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  Serial.begin(115200);
  while (!Serial) {}

  Serial.println();
  Serial.println("=== Buffer Overflow Visualizer ===");
  Serial.print("Mode: ");
  Serial.println(SAFE_COPY ? "SAFE (bounded copy)" : "UNSAFE (overflow allowed)");
  Serial.println("Type text + Enter");
  Serial.println("Try: hi");
  Serial.println("Try: AAAAAAAAB  (sets flags to 'B')");
  Serial.println("Try: AAAAAAAAD  (sets flags to 'D')");
  Serial.println("Try: AAAAAAAAG  (sets flags to 'G')");
  Serial.println("----------------------------------");
}

void loop() {
  if (!Serial.available()) return;

  String s = Serial.readStringUntil('\n');

  // Clear Packet each run so changes are obvious
  memset(&p, 0, sizeof(p));

  Serial.println();
  Serial.print("Input length = ");
  Serial.println(s.length());

  Serial.println("[Before copy]");
  dumpPacket(p);

  Serial.println("[Copy trace]");
  for (int i = 0; i < s.length(); i++) {
    uint8_t val = (uint8_t)s[i];

    Serial.print("  i=");
    Serial.print(i);
    Serial.print("  char='");
    // Print printable char or '.' if not printable
    if (val >= 32 && val <= 126) Serial.print((char)val);
    else Serial.print('.');
    Serial.print("'  byte=0x");
    if (val < 0x10) Serial.print("0");
    Serial.print(val, HEX);
    Serial.print("  bits=");
    printByteBits(val);

#if SAFE_COPY
    // Safe: never write past buf[BUF_SIZE-1] if you want room for '\0'
    if (i < BUF_SIZE) {
      p.buf[i] = (char)val;
      Serial.println("  -> wrote to buf");
    } else {
      Serial.println("  -> BLOCKED (would overflow)");
    }
#else
    // Unsafe: writes keep going past buf and into flags / beyond
    // This is intentionally vulnerable for demonstration.
    ((uint8_t*)p.buf)[i] = val;
    if (i < BUF_SIZE) Serial.println("  -> wrote to buf");
    else if (i == BUF_SIZE) Serial.println("  -> OVERFLOW wrote to flags");
    else Serial.println("  -> OVERFLOW wrote beyond flags");
#endif
  }

  Serial.println("[After copy]");
  dumpPacket(p);

  Serial.print("flags hex: 0x");
  if (p.flags < 0x10) Serial.print("0");
  Serial.println(p.flags, HEX);

  Serial.print("flags bits: ");
  printByteBits(p.flags);
  Serial.println();

  // LEDs reflect bits 0..2 of flags
  setLeds(p.flags);

  Serial.println("LED mapping: bit0->LED1, bit1->LED2, bit2->LED3");
  Serial.println("----------------------------------");
}
