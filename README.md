# ESP32 WiFi Scanner

這個專案在 ESP32 上掃描週遭 WiFi，並透過序列埠輸出 SSID、RSSI、頻道、BSSID 與加密方式。

快速上手

- 編譯並上傳（PowerShell 範例）：

```powershell
# 編譯
pio run
# 上傳（請先連接開發板）
pio run -t upload
```

- 查看序列埠輸出（請替換為實際 COM 埠號）：

```powershell
# 使用 PlatformIO 的序列監視器
pio device monitor -b 115200 -p COM3
# 或
platformio device monitor --baud 115200 --port COM3
```

注意事項

- 確認 `platformio.ini` 中的 `board` 設定與你的 ESP32 開發板相符。
- 若不確定 COM 埠，請在 Windows 的 Device Manager 查詢 "Ports (COM & LPT)"。

程式說明

- `src/main.cpp` 會每 10 秒進行一次掃描並列出所有找到的 WiFi。

如需我幫你編譯或上傳，請告訴我是否要我現在執行。