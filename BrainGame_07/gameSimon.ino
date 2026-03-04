uint8_t simon[100]; // 問題格納配列
void gameSimon(int clearHiscore) {
  gameNo = 1;
  // ゲーム回数のカウントアップ
  cntPlay = EEPROM.read(ADDR_COUNT_PLAY);
  EEPROM.write(ADDR_COUNT_PLAY, cntPlay + 1);
  delay(10);
  EEPROM.commit();  // write data to permanent storage
  displayLED(NONE);

  hiscore = EEPROM.read(ADDR_HISCORE + gameNo);
  if (hiscore == 255 || clearHiscore != 0) {
    // clear Hiscore
    hiscore = 0;
    EEPROM.write(ADDR_HISCORE + gameNo, hiscore);
    delay(10);
    EEPROM.commit();     // write data to permanent storage
    displayLED(CODE_C);  // C
  } else {
    // H
    displayLED(CODE_H);  // H
  }
  delay(400);
  displayLED(NONE);
  delay(200);
  displayLED(CODE_HC);  // 7seg g
  delay(400);
  displayLED(NONE);
  delay(200);

  displayScore(hiscore);
  displayLED(NONE);
  delay(500);

  // 乱数初期化
  srand(cntPlay + hiscore * 256);
  // Simon Game //////////////////////////////////////////////////////
  Sound(310);
  Sound(010);
  Sound(310);
  Sound(010);
  Sound(310);
  Sound(010);
  Sound(920);  // 開始サウンド

  delay(100);
  q_no = 0;
  speed = 5;
  do {
    delay(200);
    displayLED(CODE_HU);
    Sound(1205);
    Sound(005);
    displayLED(CODE_HC);
    Sound(1205);
    Sound(005);
    displayLED(CODE_HD);
    Sound(1205);
    Sound(005);
    delay(100);
    // 問題表示
    for (int i = 1; i <= q_no; i++) {
      // 配列から読み出し
      play = simon[i];
      if (speed > 1) inp = speed >> 1;
      Sound_and_LED(0, inp * 5);
      Sound_and_LED(play, speed * 5);
    }

    // 問題追加
    next = (rand() % 5) + 1;
    q_no++;

    // スピードアップ
    if (q_no > 6) speed = 4;
    if (q_no > 12) speed = 3;
    if (q_no > 18) speed = 2;
    if (q_no > 24) speed = 1;
    simon[q_no] = next;
    if (speed > 1) inp = speed >> 1;
    Sound_and_LED(0, inp * 5);
    Sound_and_LED(next, speed * 5);
    flg_gameover = 0;
    for (int i = 1; i <= q_no; i++) {
      timeover = 0;
      blinkdiv = 10;
      blinkinterval = 0;
      play = simon[i];  //問題を配列から読み出し
      do {
        ans = inputSW();
        if (ans > 5) ans = 0;
        timeover++;

        // 7seg  hyphen
        blink = ((timeover - blinkinterval) / blinkdiv) % 2;
        if (blink == 1) {
          displayLED(CODE_HC);
        } else {
          displayLED(NONE);
        }
        delay(10);
        if (timeover >= 40) {
          blinkdiv = 8;
          blinkinterval = 40;
        }
        if (timeover >= 88) {
          blinkdiv = 6;
          blinkinterval = 88;
        }
        if (timeover >= 124) {
          blinkdiv = 4;
          blinkinterval = 124;
        }
        if (timeover >= 148) {
          blinkdiv = 2;
          blinkinterval = 148;
        }
      } while (ans == 0 && timeover <= 160);
      if (timeover >= 160) {
        flg_gameover = 1;  // 	タイムオーバー
        break;
      }
      displayLED(CODE_HC);

      // 答えの表示
      Sound_and_LED(ans, 20);
      displayLED(NONE);
      // check switch off
      do {
        inp = inputSW();
      } while (inp != SWOFF);

      if (play != ans) {
        flg_gameover = 1;
        break;
      }
      // 問題数が98を超えたら、ゲームオーバー
      if (q_no>98) {
        flg_gameover = 2;
        break;
      }
    }
  } while (flg_gameover == 0);

  q_no--;
  delay(100);
  if( flg_gameover!=2){
    // 押した数字表示
    if (1 <= play || play <= 5) {
      displayLED(play);
    } else {
      displayLED(NONE);
    }
    delay(500);
    // 終了処理
    displayLED(ans);
    // sound bu- bu-
    Sound(1130);
    Sound(020);
    Sound(1140);  // ブーブー音
    delay(300);
    displayLED(NONE);
  }

  displayScore(q_no);
  delay(300);

  // Ending Sound
  if (q_no > hiscore) {
    EEPROM.write(1 + gameNo, q_no);
    delay(10);
    EEPROM.commit();  // write data to permanent storage
    // fanfanle
    Sound(110);
    Sound(310);
    Sound(510);
    Sound(810);
    Sound(010);
    Sound(510);
    Sound(810);
    Sound(010);
    Sound(510);
    Sound(310);
    Sound(010);
    Sound(110);
    Sound(410);
    Sound(410);
    Sound(410);
    Sound(410);
    Sound(510);
    Sound(110);
    Sound(440);
  } else {
    // end sound
    Sound(1210);
    Sound(020);
    Sound(1210);
    Sound(020);
    Sound(1210);
    Sound(020);
    Sound(1210);
    Sound(020);
    Sound(1210);
    Sound(020);
  }
  displayLED(NONE);
}
//