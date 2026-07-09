# 🛒 Smart Shopping Trolley

An Arduino-based smart shopping trolley that lets customers scan products with RFID, view a live running total on a TFT display, and pay via UPI QR code or receive the bill by SMS — no checkout counter needed.

**Final Year Project — E&C**

## Features

- 📡 **RFID Scanning** — Tap a product's RFID tag to add it to the cart
- ➖ **Remove Item** — Hold the remove button while scanning to take an item out of the cart
- 📺 **Live Cart Display** — TFT screen shows item name, quantity, and price in real time
- 💳 **UPI QR Payment** — Generates a scannable UPI QR code for the total amount at checkout
- 📩 **SMS Billing** — Sends an itemized bill to a configured phone number via GSM module
- 🔊 **Buzzer Feedback** — Audio cues for scan, remove, checkout, and payment confirmation
- 🔄 **Auto Reset** — Cart clears and resets after payment is confirmed

## Hardware Required

| Component | Purpose |
|---|---|
| Arduino Uno/Nano | Microcontroller |
| MFRC522 RFID Reader | Product scanning |
| RFID Tags/Cards | Attached to products |
| ST7735 TFT Display (128x160) | Cart & QR display |
| SIM800L GSM Module | SMS billing |
| 3x Push Buttons | Checkout, Remove, Payment Done |
| Buzzer | Audio feedback |

## Pin Connections

| Function | Arduino Pin |
|---|---|
| RFID SS | D10 |
| RFID RST | D9 |
| TFT CS | D8 |
| TFT DC | D7 |
| TFT RST | D6 |
| GSM RX | D4 |
| GSM TX | D3 |
| Checkout Button | D2 |
| Buzzer | D5 |
| Remove Button | A5 |
| Payment Done / Reset Button | A4 |

## Libraries Used

Install these via the Arduino IDE Library Manager:

- [`MFRC522`](https://github.com/miguelbalboa/rfid) — RFID reader
- [`Adafruit_GFX`](https://github.com/adafruit/Adafruit-GFX-Library) — Graphics core
- [`Adafruit_ST7735`](https://github.com/adafruit/Adafruit-ST7735-Library) — TFT display driver
- [`qrcode`](https://github.com/ricmoo/QRCode) — QR code generation
- `SoftwareSerial` — Built-in, for GSM communication
- `SPI` — Built-in, for RFID/TFT

## Setup

1. Wire the components as per the pin table above.
2. Install the required libraries listed above.
3. Update the product database in the sketch (`products[]`) with your own RFID tag UIDs and prices.
4. Update the phone number in `sendSMS()` and the UPI ID in `showQR()` with your own — **do not leave the originals in a public repo**.
5. Upload `smart_shopping_trolley.ino` to your Arduino.
6. Power on. The trolley shows a welcome screen, then the empty cart.

## How It Works

1. **Scan** a product's RFID tag → it's added to the cart and shown on the TFT.
2. **Hold Remove button + scan** the same tag → decreases quantity / removes item.
3. **Press Checkout** → generates a UPI QR code on-screen for the total, and sends an SMS bill via GSM.
4. Customer scans the QR with any UPI app (BHIM/GPay/PhonePe) and pays.
5. **Press Payment Done** → shows a thank-you screen, then resets the cart for the next customer.

## ⚠️ Note on Sensitive Data

The original sketch has a phone number and UPI ID hardcoded directly in the source. Before publishing, consider moving these into a separate `config.h` file (see `.gitignore`) so your personal details aren't exposed in a public repository:

```cpp
// config.h (not committed to git)
#define PHONE_NUMBER "+91XXXXXXXXXX"
#define UPI_ID "yourid@bank"
```

Then in the main sketch:
```cpp
#include "config.h"
```

## License

MIT — see [LICENSE](LICENSE)
