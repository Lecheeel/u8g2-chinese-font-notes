// 字库：先运行 fonts/build_font.sh 生成 src/u8g2_font_wqy13_t_notes.c
#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

extern "C" const uint8_t u8g2_font_wqy13_t_notes[];

#define PIN_OLED_SCL PB6
#define PIN_OLED_SDA PB7

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/U8X8_PIN_NONE);

void setup() {
  Serial.begin(115200);
  Wire.setSCL(PIN_OLED_SCL);
  Wire.setSDA(PIN_OLED_SDA);
  Wire.begin();
  u8g2.begin();
  u8g2.enableUTF8Print();
  u8g2.setFontMode(1);

  Serial.println(F("u8g2-chinese-font-notes"));
}

void loop() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_wqy13_t_notes);

  // 字符须全部出现在 fonts/notes_zh.map 中
  u8g2.drawUTF8(0, 14, "字库裁剪原理");
  u8g2.drawUTF8(0, 30, "文泉驿10pt BDF");
  u8g2.drawUTF8(0, 46, "bdfconv生成");
  u8g2.drawUTF8(0, 62, "见 fonts/README");

  u8g2.sendBuffer();
  delay(500);
}
