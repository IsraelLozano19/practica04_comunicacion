#include <SoftwareSerial.h>

/* ===== CONFIG ===== */
#define IS_MEGA false 
String key = "CLAVE123";
#if IS_MEGA
  #define serialPC Serial
  #define serialLink Serial1
#else
  SoftwareSerial serialLink(2,3);
  #define serialPC Serial
#endif

/* ===== BYTE → HEX ===== */
String byteToHex(byte b) {
  const char hex[] = "0123456789ABCDEF";
  String s = "";
  s += hex[b >> 4];
  s += hex[b & 0x0F];
  return s;
}

/* ===== HEX → BYTE ===== */
byte hexToByte(char h, char l) {
  byte hi = (h <= '9') ? h - '0' : h - 'A' + 10;
  byte lo = (l <= '9') ? l - '0' : l - 'A' + 10;
  return (hi << 4) | lo;
}


/* ===== CIFRAR ===== */
String xorEncrypt(String txt) {
  String out = "";
  for (int i = 0; i < txt.length(); i++) {
    byte t = txt[i];
    byte k = key[i % key.length()];
    byte c = t ^ k;
    out += byteToHex(c);
  }
  return out;
}

/* ===== DESCIFRAR ===== */
String xorDecrypt(String hex) {
  String out = "";
  for (int i = 0; i < hex.length(); i += 2) {
    byte c = hexToByte(hex[i], hex[i+1]);
    byte k = key[(i/2) % key.length()];
    byte t = c ^ k;
    out += char(t);
  }
  return out;
}

void setup() {
  serialPC.begin(9600);
  serialPC.setTimeout(50);
  serialLink.begin(9600);
  serialPC.println("Sistema XOR HEX listo");
}

void loop() {
  /* ===== ENVIAR ===== */
  if (serialPC.available()) {
    String msg = serialPC.readStringUntil('\n');
    msg.trim();
    if (msg.length() > 0) {
      String cifrado = xorEncrypt(msg);
      serialLink.println(cifrado);
      serialPC.println("Enviado cifrado: " + cifrado);
    }
  }

  /* ===== RECIBIR ===== */
  if (serialLink.available()) {
    String recibido = serialLink.readStringUntil('\n');
    recibido.trim();
    String claro = xorDecrypt(recibido);
    serialPC.println("Recibido cifrado: " + recibido);
    serialPC.println("Descifrado: " + claro);
  }
}