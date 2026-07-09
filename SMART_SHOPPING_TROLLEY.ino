#include <SPI.h>
#include <MFRC522.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <qrcode.h>
#include <SoftwareSerial.h>

// ---------- PINS ----------
#define SS_PIN    10
#define RST_PIN   9
#define TFT_CS    8
#define TFT_DC    7
#define TFT_RST   6

// --- BUTTONS ---
#define BTN_CHECKOUT   2   // Checkout Button (D2)
#define BTN_REMOVE     A5  // Remove Button (A5)
#define BTN_PAY_DONE   A4  // Payment Done / Reset Button (A4)
#define BUZZER_PIN     5   // Buzzer (D5)

// GSM Module
#define GSM_RX    4 
#define GSM_TX    3

// ---------- OBJECTS ----------
MFRC522 mfrc522(SS_PIN, RST_PIN);
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);
SoftwareSerial gsm(GSM_RX, GSM_TX);

// ---------- DATA ----------
struct CartItem {
  String name;
  int quantity;
  int price;
};

CartItem cart[5]; 
int cartCount = 0;
int totalAmount = 0;
bool isShowingQR = false;
bool isRemoveMode = false; 

// Buffer for QR Code
uint8_t qrcodeData[256]; 

// ---------- PRODUCT DATABASE ----------
struct Product {
  String uid;
  String name;
  int price;
};

Product products[] = {
  {"C9A16306", "Milk", 15},  
  {"691C0A07", "Tomato", 20},  
  {"A9A4D406", "Sugar", 10},  
  {"23E50A07", "Oil", 25},    
  {"3B4B0B07", "Biscuit", 30} 
};

// ---------- GSM SEND SMS FUNCTION (MEMORY OPTIMIZED) ----------
void sendSMS() {
  tone(BUZZER_PIN, 1500, 100); // Beep: Sending Started

  gsm.println(F("AT+CMGF=1")); // Use F() to save RAM
  delay(1000);

  gsm.print(F("AT+CMGS=\"+917348874407\"\r")); 
  delay(1000);

  // Send body piece by piece to prevent crash
  gsm.print(F("SMART MART-Here is Your Bill:\n"));
  
  for (int i = 0; i < cartCount; i++) {
    gsm.print(cart[i].name);
    gsm.print(F(" x"));
    gsm.print(cart[i].quantity);
    gsm.print(F(": Rs "));
    gsm.print(cart[i].quantity * cart[i].price);
    gsm.print(F("\n"));
    delay(50); 
  }
  
  gsm.print(F("Total Amount To Pay: Rs "));
  gsm.print(totalAmount);
  
  delay(500);
  gsm.write(26); // Ctrl+Z to send
  delay(2000);   // Give it time to send
  
  // Beep: Sending Finished (System is Alive)
  tone(BUZZER_PIN, 3000, 100);
  delay(100);
  tone(BUZZER_PIN, 3000, 100);
}

// ---------- QR FUNCTION (OPTIMIZED) ----------
void showQR() {
  tft.fillScreen(ST77XX_WHITE);
  
  // Build string carefully
  String upiLink = "upi://pay?pa=sindhoor20@ybl&pn=SmartMart&am=";
  upiLink += totalAmount;
  upiLink += "&cu=INR";

  QRCode qrcode;
  uint8_t version = 5;
  qrcode_initText(&qrcode, qrcodeData, version, ECC_LOW, upiLink.c_str());

  int scale = 3; 
  int offsetX = (128 - (qrcode.size * scale)) / 2;
  int offsetY = (160 - (qrcode.size * scale)) / 2 - 15; 

  for (int y = 0; y < qrcode.size; y++) {
    for (int x = 0; x < qrcode.size; x++) {
      if (qrcode_getModule(&qrcode, x, y)) {
        tft.fillRect(offsetX + (x * scale),
                     offsetY + (y * scale),
                     scale, scale,
                     ST77XX_BLACK);
      }
    }
  }

  int textY = offsetY + (qrcode.size * scale) + 10;
  tft.setCursor(10, textY);
  tft.setTextColor(ST77XX_BLACK);
  tft.setTextSize(1);
  tft.print("QR PAY: Rs ");
  tft.setTextSize(2);
  tft.print(totalAmount);

  tft.setTextColor(ST77XX_RED);
  tft.setTextSize(1);
  tft.setCursor(10, textY + 20);
  tft.print("PAY USING BHIM/UPI");
  
  isShowingQR = true; 
}

// ---------- THANK YOU SCREEN ----------
void showThankYou() {
  tft.fillScreen(ST77XX_BLACK);
  
  tft.setTextColor(ST77XX_GREEN);
  tft.setTextSize(2);
  tft.setCursor(15, 30);
  tft.println("PAYMENT");
  tft.setCursor(15, 50);
  tft.println("DONE!");

  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(10, 80);
  tft.println("Thank You For");
  tft.setCursor(10, 95);
  tft.println("Shopping!");
  
  tft.setTextColor(ST77XX_YELLOW);
  tft.setCursor(10, 120);
  tft.println("Have a Nice Day!");
}

// ---------- UI FUNCTION ----------
void showWelcome() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2.5);
  tft.setCursor(3, 8);
  tft.println("WELCOME TOOUR SMART SHOPPING  TROLLEY.            FINAL YEARPROJECT   E AND C");
  delay(2500); 
}

void showCart() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(1); 
  tft.setTextColor(ST77XX_CYAN);
  tft.setCursor(5, 5);
  tft.println("ITEM      QTY  PRICE");
  tft.drawLine(0, 15, 128, 15, ST77XX_WHITE);

  for (int i = 0; i < cartCount; i++) {
    int y = 25 + (i * 15);
    tft.setCursor(5, y);
    tft.setTextColor(ST77XX_YELLOW);
    tft.print(cart[i].name);
    tft.setCursor(65, y);
    tft.print(cart[i].quantity);
    tft.setCursor(100, y);
    tft.print(cart[i].quantity * cart[i].price);
  }

  tft.fillRect(0, 140, 128, 20, 0x4208); 
  tft.setCursor(10, 145);
  tft.setTextColor(ST77XX_WHITE);
  tft.print("TOTAL: Rs ");
  tft.print(totalAmount);
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(9600);
  gsm.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();

  tft.initR(INITR_BLACKTAB);
  tft.setRotation(0);

  pinMode(BTN_CHECKOUT, INPUT_PULLUP);
  pinMode(BTN_REMOVE, INPUT_PULLUP);
  pinMode(BTN_PAY_DONE, INPUT_PULLUP);
  
  pinMode(BUZZER_PIN, OUTPUT); 

  tone(BUZZER_PIN, 2000, 100); // Startup Beep

  showWelcome();
  showCart();
}

// ---------- LOOP ----------
void loop() {
  
  // ----- PAYMENT DONE BUTTON (A4) -----
  if (digitalRead(BTN_PAY_DONE) == LOW) {
    
    // Success Sound
    tone(BUZZER_PIN, 1000, 100);
    delay(100);
    tone(BUZZER_PIN, 2000, 100);
    delay(100);
    tone(BUZZER_PIN, 3000, 200);

    // Show Thank You Message
    showThankYou();
    delay(3000); // Wait 3 seconds
    
    // RESET
    cartCount = 0;
    totalAmount = 0;
    isShowingQR = false;
    for(int i=0; i<5; i++) { cart[i].quantity = 0; }
    
    showWelcome();
    showCart();
    
    // Non-blocking wait
    delay(500); 
  }

  // ----- CHECKOUT BUTTON (D2) -----
  if (digitalRead(BTN_CHECKOUT) == LOW) {
    if (!isShowingQR && totalAmount > 0) {
      tone(BUZZER_PIN, 1000, 100); 
      delay(150);
      tone(BUZZER_PIN, 2000, 200); 
      delay(200);
      
      showQR();
      sendSMS(); // Now memory safe
    }
    delay(500); // Debounce
  }

  // ----- RFID SCAN -----
  if (!isShowingQR && mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {

    String uid = "";
    for (byte i = 0; i < mfrc522.uid.size; i++) {
      uid += (mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
      uid += String(mfrc522.uid.uidByte[i], HEX);
    }
    uid.toUpperCase();

    String name = "";
    int price = 0;

    for (int i = 0; i < sizeof(products) / sizeof(products[0]); i++) {
      if (products[i].uid == uid) {
        name = products[i].name;
        price = products[i].price;
        break;
      }
    }

    if (name != "") {
      bool removeMode = (digitalRead(BTN_REMOVE) == LOW);

      if (removeMode) {
        isRemoveMode = true; 
        tone(BUZZER_PIN, 1000, 80); 

        for (int i = 0; i < cartCount; i++) {
          if (cart[i].name == name) {
            cart[i].quantity--;
            totalAmount -= price;

            if (cart[i].quantity <= 0) {
              for (int j = i; j < cartCount - 1; j++) {
                cart[j] = cart[j + 1];
              }
              cartCount--;
            }
            break;
          }
        }
      } else {
        isRemoveMode = false; 
        tone(BUZZER_PIN, 2000, 80); 

        bool found = false;
        for (int i = 0; i < cartCount; i++) {
          if (cart[i].name == name) {
            cart[i].quantity++;
            found = true;
            break;
          }
        }
        if (!found && cartCount < 5) {
          cart[cartCount] = {name, 1, price};
          cartCount++;
        }
        totalAmount += price;
      }

      showCart();
      delay(1000);
      mfrc522.PICC_HaltA();
    }
  }
}