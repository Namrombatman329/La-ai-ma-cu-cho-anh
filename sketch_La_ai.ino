#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "La_ai.h" 

// --- CẤU HÌNH CHÂN CHO ESP32-C3 ---
#define OLED_MOSI   3   
#define OLED_CLK    2   
#define OLED_DC     7   
#define OLED_CS     10   
#define OLED_RESET  1 

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Khởi tạo màn hình OLED với Software SPI
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, OLED_MOSI, OLED_CLK, OLED_DC, OLED_RESET, OLED_CS);

void setup() {
  // Khởi tạo Serial để kiểm tra lỗi nếu cần
  Serial.begin(115200);

  // Bắt đầu khởi động màn hình
  if(!display.begin(SSD1306_SWITCHCAPVCC)) {
    Serial.println(F("Lỗi: Không kết nối được với OLED"));
    for(;;); 
  }

  display.clearDisplay();
  display.display();
}

void loop() {
  // Chạy vòng lặp GIF
  for (uint16_t frame = 0; frame < LA_AI_FRAME_COUNT; frame++) {
    display.clearDisplay();

    // Vẽ frame hiện tại từ file La_ai.h
    // La_ai[frame] lấy dữ liệu từ bộ nhớ Flash
    display.drawBitmap(0, 0, La_ai[frame], LA_AI_WIDTH, LA_AI_HEIGHT, SSD1306_WHITE);

    // Hiển thị lên màn hình
    display.display();

    // Delay dựa theo mảng thời gian trong file h
    delay(La_ai_delays[frame]);
  }
}