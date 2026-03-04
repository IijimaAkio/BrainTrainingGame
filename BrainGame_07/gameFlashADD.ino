void gameFlashADD(int clearHiscore){
    gameNo = 0;
    // ゲーム回数のカウントアップ
    cntPlay = EEPROM.read(ADDR_COUNT_PLAY);
    EEPROM.write(ADDR_COUNT_PLAY, cntPlay + 1);
    delay(10);
    EEPROM.commit();  // write data to permanent storage
    displayLED(NONE);

    hiscore = EEPROM.read(ADDR_HISCORE + gameNo);
    if (hiscore == 255 || clearHiscore != 0 ) {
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

    // Flash Add Game //////////////////////////////////////////////////////
    q_no = 0;
    speed = c_spd = 100;
    before_q = 99;
    do {
      delay(250);

      ans = 0;
      if ((q_no + 3) % 3 == 0) {
        for (int i = 1; i <= (q_no + 3) / 3 + 1; i++) {
          displayLED(CODE_HC);
          Sound(1215);
          Sound(015);
          displayLED(NONE);
          c_spd = 80 - q_no * 3;
          if (c_spd < 50) c_spd = 50;
          delay(c_spd);
        }
        delay(c_spd);
      }
      delay(200);

      for (int i = 1; i <= (q_no + 3) / 3 + 1; i++) {
        // 問題表示
        do {
          prob = (rand() % 10);
        } while (before_q == prob);
        displayLED(prob);
        before_q = prob;

        sndlen = 40 - q_no;
        if (sndlen < 5) sndlen = 5;
        Sound((prob + 1) * 100 + sndlen);

        displayLED(NONE);
        delay(speed);
        ans = (ans + prob) % 10;
      }
      q_no++;
      // スピード設定
      speed = 80 - q_no * 3;
      if (speed < 15) speed = 15;
      flg_gameover = 0;
      timeover = 0;
      blinkdiv = 10;
      blinkinterval = 0;
      do {
        play = inputSW();
        delay(20);
        timeover++;

        // 点滅表示
        blink = ((timeover - blinkinterval) / blinkdiv) % 2;
        if (blink == 0) {
          displayLED(CODE_HC);
        } else {
          displayLED(NONE);
        }

        if (timeover >= 60) {
          blinkdiv = 8;
          blinkinterval = 40;
        }
        if (timeover >= 132) {
          blinkdiv = 6;
          blinkinterval = 88;
        }
        if (timeover >= 186) {
          blinkdiv = 4;
          blinkinterval = 124;
        }
        if (timeover >= 222) {
          blinkdiv = 2;
          blinkinterval = 148;
        }
      } while (play >= 10 && timeover <= 240);
      if (timeover >= 240) {
        flg_gameover = 1;  // 	時間オーバー
        break;
      }

      // スイッチが離されるまで
      while (inp = inputSW(), inp == SWOFF)
        ;

      // 押した数字表示
      displayLED(play);
      Sound((play + 1) * 100 + 30);
      displayLED(NONE);
      delay(3 * 10);

      // 	答え合わせ
      if (play != ans) {
        flg_gameover = 1;
        break;
      }
      delay(250);
    } while (flg_gameover == 0);
    q_no--;
    // 終了処理
    delay(200);
    displayLED(ans);
    // sound bu- bu-
    Sound(1130);
    Sound(020);
    Sound(1140);  // ブーブー音
    delay(300);
    displayLED(NONE);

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