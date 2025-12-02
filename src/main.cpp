#include <Arduino.h>
#include <WiFi.h>

const char* authModeToString(wifi_auth_mode_t mode) {
  switch (mode) {
    case WIFI_AUTH_OPEN: return "OPEN";
    case WIFI_AUTH_WEP: return "WEP";
    case WIFI_AUTH_WPA_PSK: return "WPA_PSK";
    case WIFI_AUTH_WPA2_PSK: return "WPA2_PSK";
    case WIFI_AUTH_WPA_WPA2_PSK: return "WPA/WPA2_PSK";
    case WIFI_AUTH_WPA2_ENTERPRISE: return "WPA2_ENTERPRISE";
    case WIFI_AUTH_WPA3_PSK: return "WPA3_PSK";
    case WIFI_AUTH_WPA2_WPA3_PSK: return "WPA2/WPA3_PSK";
    default: return "UNKNOWN";
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println();
  Serial.println("ESP32 WiFi Scanner");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);
}

void loop() {
  Serial.println("Starting WiFi scan...");
  int n = WiFi.scanNetworks();
  if (n == 0) {
    Serial.println("No networks found");
  } else {
    Serial.printf("Found %d networks:\n", n);
    for (int i = 0; i < n; ++i) {
      String ssid = WiFi.SSID(i);
      int32_t rssi = WiFi.RSSI(i);
      int channel = WiFi.channel(i);
      String bssid = WiFi.BSSIDstr(i);
      wifi_auth_mode_t auth = WiFi.encryptionType(i);
      Serial.printf("%d: %s  RSSI:%d dBm  Ch:%d  BSSID:%s  Auth:%s\n",
                    i + 1, ssid.c_str(), rssi, channel, bssid.c_str(), authModeToString(auth));
    }
  }
  Serial.println();
  // Wait 10 seconds before next scan
  delay(10000);
}