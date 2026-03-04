//スイッチ入力
uint8_t inputSW(void) {
  uint8_t inp = 0, play;
  inp += digitalRead(SW1) * 32;
  inp += digitalRead(SW2) * 16;
  inp += digitalRead(SW3) * 8;
  inp += digitalRead(SW4) * 4;
  inp += digitalRead(SW5) * 2;
  inp += digitalRead(SW6);
  switch (inp) {
      // 12345s
    case 0b011111: play = 1; break;
    case 0b101111: play = 2; break;
    case 0b110111: play = 3; break;
    case 0b111011: play = 4; break;
    case 0b111101: play = 5; break;
    case 0b011110: play = 6; break;
    case 0b101110: play = 7; break;
    case 0b110110: play = 8; break;
    case 0b111010: play = 9; break;
    case 0b111100: play = 0; break;
    case 0b111111: play = SWOFF; break;
    case 0b111110: play = SWFLASHADD; break;
//    case 0b011110: play = SWSIMON; break;
    default: play = NONE; break;
  }
  return play;
}

void displayLED(int code) {
  switch (code) {
    case 0:
      digitalWrite(SEG_A, 1);
      digitalWrite(SEG_B, 1);
      digitalWrite(SEG_C, 1);
      digitalWrite(SEG_D, 1);
      digitalWrite(SEG_E, 1);
      digitalWrite(SEG_F, 1);
      digitalWrite(SEG_G, 0);
      break;
    case 1:
      digitalWrite(SEG_A, 0);
      digitalWrite(SEG_B, 1);
      digitalWrite(SEG_C, 1);
      digitalWrite(SEG_D, 0);
      digitalWrite(SEG_E, 0);
      digitalWrite(SEG_F, 0);
      digitalWrite(SEG_G, 0);
      break;
    case 2:
      digitalWrite(SEG_A, 1);
      digitalWrite(SEG_B, 1);
      digitalWrite(SEG_C, 0);
      digitalWrite(SEG_D, 1);
      digitalWrite(SEG_E, 1);
      digitalWrite(SEG_F, 0);
      digitalWrite(SEG_G, 1);
      break;
    case 3:
      digitalWrite(SEG_A, 1);
      digitalWrite(SEG_B, 1);
      digitalWrite(SEG_C, 1);
      digitalWrite(SEG_D, 1);
      digitalWrite(SEG_E, 0);
      digitalWrite(SEG_F, 0);
      digitalWrite(SEG_G, 1);
      break;
    case 4:
      digitalWrite(SEG_A, 0);
      digitalWrite(SEG_B, 1);
      digitalWrite(SEG_C, 1);
      digitalWrite(SEG_D, 0);
      digitalWrite(SEG_E, 0);
      digitalWrite(SEG_F, 1);
      digitalWrite(SEG_G, 1);
      break;
    case 5:
      digitalWrite(SEG_A, 1);
      digitalWrite(SEG_B, 0);
      digitalWrite(SEG_C, 1);
      digitalWrite(SEG_D, 1);
      digitalWrite(SEG_E, 0);
      digitalWrite(SEG_F, 1);
      digitalWrite(SEG_G, 1);
      break;
    case 6:
      digitalWrite(SEG_A, 1);
      digitalWrite(SEG_B, 0);
      digitalWrite(SEG_C, 1);
      digitalWrite(SEG_D, 1);
      digitalWrite(SEG_E, 1);
      digitalWrite(SEG_F, 1);
      digitalWrite(SEG_G, 1);
      break;
    case 7:
      digitalWrite(SEG_A, 1);
      digitalWrite(SEG_B, 1);
      digitalWrite(SEG_C, 1);
      digitalWrite(SEG_D, 0);
      digitalWrite(SEG_E, 0);
      digitalWrite(SEG_F, 0);
      digitalWrite(SEG_G, 0);
      break;
    case 8:
      digitalWrite(SEG_A, 1);
      digitalWrite(SEG_B, 1);
      digitalWrite(SEG_C, 1);
      digitalWrite(SEG_D, 1);
      digitalWrite(SEG_E, 1);
      digitalWrite(SEG_F, 1);
      digitalWrite(SEG_G, 1);
      break;
    case 9:
      digitalWrite(SEG_A, 1);
      digitalWrite(SEG_B, 1);
      digitalWrite(SEG_C, 1);
      digitalWrite(SEG_D, 1);
      digitalWrite(SEG_E, 0);
      digitalWrite(SEG_F, 1);
      digitalWrite(SEG_G, 1);
      break;
    case 10:  // H
      digitalWrite(SEG_A, 0);
      digitalWrite(SEG_B, 1);
      digitalWrite(SEG_C, 1);
      digitalWrite(SEG_D, 0);
      digitalWrite(SEG_E, 1);
      digitalWrite(SEG_F, 1);
      digitalWrite(SEG_G, 1);
      break;
    case 11:  // C
      digitalWrite(SEG_A, 1);
      digitalWrite(SEG_B, 0);
      digitalWrite(SEG_C, 0);
      digitalWrite(SEG_D, 1);
      digitalWrite(SEG_E, 1);
      digitalWrite(SEG_F, 1);
      digitalWrite(SEG_G, 0);
      break;
    case 12:  // -1
      digitalWrite(SEG_A, 0);
      digitalWrite(SEG_B, 0);
      digitalWrite(SEG_C, 0);
      digitalWrite(SEG_D, 1);
      digitalWrite(SEG_E, 0);
      digitalWrite(SEG_F, 0);
      digitalWrite(SEG_G, 0);
      break;
    case 13:  // -2
      digitalWrite(SEG_A, 0);
      digitalWrite(SEG_B, 0);
      digitalWrite(SEG_C, 0);
      digitalWrite(SEG_D, 0);
      digitalWrite(SEG_E, 0);
      digitalWrite(SEG_F, 0);
      digitalWrite(SEG_G, 1);
      break;
    case 14:  // -3
      digitalWrite(SEG_A, 1);
      digitalWrite(SEG_B, 0);
      digitalWrite(SEG_C, 0);
      digitalWrite(SEG_D, 0);
      digitalWrite(SEG_E, 0);
      digitalWrite(SEG_F, 0);
      digitalWrite(SEG_G, 0);
      break;
    case 15:  // CODE_UCC
      digitalWrite(SEG_A, 1);
      digitalWrite(SEG_B, 0);
      digitalWrite(SEG_C, 0);
      digitalWrite(SEG_D, 0);
      digitalWrite(SEG_E, 0);
      digitalWrite(SEG_F, 0);
      digitalWrite(SEG_G, 0);
      break;
    default:  // None
      digitalWrite(SEG_A, 0);
      digitalWrite(SEG_B, 0);
      digitalWrite(SEG_C, 0);
      digitalWrite(SEG_D, 0);
      digitalWrite(SEG_E, 0);
      digitalWrite(SEG_F, 0);
      digitalWrite(SEG_G, 0);
      break;
  }
}

void Sound(int oto) {  // XX00:oto 00XX: length
  int snd_len = (oto % 100) * 15;
  switch (oto / 100) {
    case 1: tone(BUZZER, 523, snd_len); break;    // do  523Hz
    case 2: tone(BUZZER, 587, snd_len); break;    // re  587Hz
    case 3: tone(BUZZER, 659, snd_len); break;    // mi  659Hz
    case 4: tone(BUZZER, 698, snd_len); break;    // fa  698Hz
    case 5: tone(BUZZER, 784, snd_len); break;    // so  784Hz
    case 6: tone(BUZZER, 880, snd_len); break;    // ra  880Hz
    case 7: tone(BUZZER, 987, snd_len); break;    // si  987Hz
    case 8: tone(BUZZER, 1046, snd_len); break;   // do 1046Hz
    case 9: tone(BUZZER, 1174, snd_len); break;   // re 1174Hz
    case 10: tone(BUZZER, 1318, snd_len); break;  // mi 1318Hz
    case 11: tone(BUZZER, 440, snd_len); break;   // bu-bu- 440Hz
    case 12: tone(BUZZER, 1760, snd_len); break;  // ra 1760Hz
    default: noTone(BUZZER); break;               //
  }
  delay(snd_len);
}

void Sound_and_LED(char no, char speed) {
  switch (no) {
    case 1:
      displayLED(1);
      Sound(100 + speed);
      break;
    case 2:
      displayLED(2);
      Sound(200 + speed);
      break;
    case 3:
      displayLED(3);
      Sound(300 + speed);
      break;
    case 4:
      displayLED(4);
      Sound(400 + speed);
      break;
    case 5:
      displayLED(5);
      Sound(500 + speed);
      break;
    default:
      displayLED(NONE);
      Sound(speed);
      break;
  }
  displayLED(NONE);
}

void displayScore(char score) {
  // display Score
  delay(200);
  if ((score / 100) != 0) {
    displayLED(score / 100);  // 7seg
    delay(400);
    displayLED(NONE);  // 7seg none
    delay(100);
  }
  if ((score / 10) != 0) {
    displayLED((score / 10) % 10);  // 7seg
    delay(400);
    displayLED(NONE);  // 7seg none
    delay(100);
  }
  displayLED(score % 10);  // 7seg
  delay(400);
}

