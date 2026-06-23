#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite scrollSprite = TFT_eSprite(&tft);

// 滚动文字内容（英文，TFT_eSPI 默认字体对中文支持需额外字库）
const char* scrollText = ">>> Hello ESP32-2432S028!  Scrolling Text Demo  <<< ";

// 滚动参数
int16_t textX = 240;          // 起始 X（屏幕右侧）
int16_t textY = 20;           // 在 sprite 内的垂直位置
int16_t scrollY = 135;        // sprite 在屏幕上的 Y 位置
int16_t speed = 2;            // 每次左移像素
uint16_t textColor = TFT_YELLOW;
uint16_t bgColor = TFT_BLACK;

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("ESP32-2432S028 Scrolling Text Demo");

  // 初始化显示屏
  tft.init();
  tft.setRotation(0);               // 0: 竖屏 240x320
  tft.fillScreen(bgColor);
  tft.setSwapBytes(true);

  // 开启背光
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  // 创建滚动区域 sprite（宽=屏幕宽，高=40）
  scrollSprite.createSprite(tft.width(), 40);
  scrollSprite.fillSprite(bgColor);

  // 顶部固定标题
  tft.setTextColor(TFT_CYAN, bgColor);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("ESP32-2432S028", tft.width() / 2, 80, 4);
  tft.setTextColor(TFT_WHITE, bgColor);
  tft.drawString("Scrolling Text Demo", tft.width() / 2, 115, 2);
}

void loop() {
  // 清屏 sprite
  scrollSprite.fillSprite(bgColor);

  // 在 sprite 中绘制文字
  scrollSprite.setTextColor(textColor);
  scrollSprite.setTextDatum(ML_DATUM);  // 左中对齐
  scrollSprite.setTextSize(1);
  scrollSprite.drawString(scrollText, textX, textY, 4);

  // 将 sprite 推到屏幕
  scrollSprite.pushSprite(0, scrollY);

  // 更新位置
  textX -= speed;

  // 获取文字宽度，完全移出左侧后回到右侧
  int16_t textWidth = scrollSprite.textWidth(scrollText, 4);
  if (textX < -textWidth) {
    textX = tft.width();
  }

  delay(20);  // 控制刷新率
}
