#include <EEPROM.h>
// EEPROMアドレス定義
#define ADDR_COUNT_PLAY 0  // プレイ数
#define ADDR_HISCORE 1     // ハイスコア

// ポート定義
#define SERIAL_RX 16

#define SEG_A 11
#define SEG_B 8
#define SEG_C 10
#define SEG_D 12
#define SEG_E 6
#define SEG_F 16
#define SEG_G 2
#define SW1 9
#define SW2 7
#define SW3 1
#define SW4 0
#define SW5 4
#define SW6 3
#define BUZZER 5

// LED表示文字定義
#define NONE 99
#define CODE_H 10
#define CODE_C 11
#define CODE_HD 12   // 7seg d
#define CODE_HC 13   // 7seg g
#define CODE_HU 14   // 7seg a
#define CODE_UCD 15  // 7seg agd

#define SWSIMON 6
#define SWFLASHADD 97
#define SWOFF 98

int cntPlay, hiscore, gameNo, next;
int q_no, speed, play, c_spd, before_q, ans, inp, prob, sndlen, flg_gameover, timeover;
int blinkdiv, blinkinterval, blink;

//割り込み処理
void ISR() {
  // スタンバイモード無効
  NVIC->SCTLR &= ~(1 << 2 | 1 << 3);
  // 通常のプログラムに移行
  NVIC->SCTLR &= ~(1 << 1); //SLEEPONEXIT enters the main program
  SystemInit();
}

void setup() {
  uint8_t work;
  // RESET button シームレススイッチ
  if (FLASH->STATR & (1 << 14)) NVIC_SystemReset();
  SystemReset_StartMode(Start_Mode_BOOT);
  pinMode(PD4, OUTPUT);

  // PD1をGPIOとして利用する設定
  pinV32_DisconnectDebug(PD_1);  // Disable SWIO (the argument is not "PD1")

  Serial.begin(9600);
  pinMode(SERIAL_RX, OUTPUT);  // シリアルRXをGPIOで使用
  digitalWrite(SERIAL_RX, 0);
  //ポート初期化
  pinMode(SEG_A, OUTPUT);
  pinMode(SEG_B, OUTPUT);
  pinMode(SEG_C, OUTPUT);
  pinMode(SEG_D, OUTPUT);
  pinMode(SEG_E, OUTPUT);
  pinMode(SEG_F, OUTPUT);
  pinMode(SEG_G, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(SW1, INPUT_PULLUP);
  pinMode(SW2, INPUT_PULLUP);
  pinMode(SW3, INPUT_PULLUP);
  pinMode(SW4, INPUT_PULLUP);
  pinMode(SW5, INPUT_PULLUP);
  pinMode(SW6, INPUT_PULLUP);
  EEPROM.begin();
  // スタンバイモードから復帰するための外部割込み処理　SW6 PC1(3)による割り込み
  attachInterrupt(digitalPinToInterrupt(PC1), GPIO_Mode_IPU, ISR, EXTI_Mode_Interrupt, EXTI_Trigger_Falling);
}

void loop() {
  int swmode = 0, sw_in, clearHiscore;
  while (sw_in = inputSW(), sw_in == SWOFF);
  long time_before = millis();
  // ゲーム選択（スイッチ入力）　スイッチを離すまで待つ
  do {
    sw_in = inputSW();
    if (sw_in == SWFLASHADD) swmode = 1;
    if (sw_in == SWSIMON) swmode = 2;
  } while (!(swmode != 0 && sw_in == SWOFF));
  long time_sw = millis() - time_before;
  clearHiscore = 0;
  // ボタンを３秒以上押していると、ハイスコアをクリアする
  if (time_sw > 3000) clearHiscore = 1;

  if (swmode == 1) {
    // フラッシュ暗算ゲーム
    gameFlashADD(clearHiscore);
  }
  if (swmode == 2) {
    // 記憶ゲーム（サイモン）
    gameSimon(clearHiscore);
  }
  // スタンバイモードに移行
  NVIC->SCTLR |= (1 << 2 | 1 << 3); //SLEEPDEEP   deepsleep
  NVIC->SCTLR |= (1 << 1); //SLEEPONEXIT  low-power mode
  PWR->CTLR &= PWR_CTLR_PDDS;
  __WFI();    // スタンバイモードにする

}
//