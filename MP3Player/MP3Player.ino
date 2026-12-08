#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// DFPlayer用 SoftwareSerial
SoftwareSerial mp3Serial(11, 10);  // RX, TX
DFRobotDFPlayerMini mp3;

// ボタンピン
const int BTN_VOL_DOWN = A5;
const int BTN_VOL_UP   = 2;
const int BTN_NEXT     = A4;
const int BTN_PREV     = 4;
const int BTN_PLAY     = 5;

// 音量設定
int volume = 20;  // 0～30
const int VOL_MIN = 0;
const int VOL_MAX = 30;

// 曲管理
int currentTrack = 1;
const int MAX_TRACK = 19;

// 再生状態
bool isPlaying = true;

// チャタリング対策
unsigned long lastPress = 0;
const unsigned long debounceTime = 200;

void setup() {
  pinMode(BTN_VOL_DOWN, INPUT_PULLUP);
  pinMode(BTN_VOL_UP,   INPUT_PULLUP);
  pinMode(BTN_NEXT,     INPUT_PULLUP);
  pinMode(BTN_PREV,     INPUT_PULLUP);
  pinMode(BTN_PLAY,     INPUT_PULLUP);

  Serial.begin(9600);
  mp3Serial.begin(9600);

  if (!mp3.begin(mp3Serial)) {
    Serial.println("DFPlayer Mini 初期化失敗");
    while (1);
  }

  mp3.volume(volume);
  mp3.play(currentTrack);
}

void loop() {

  // ===== 同時押し判定（最優先）=====
  if (digitalRead(BTN_PREV) == LOW &&
      digitalRead(BTN_NEXT) == LOW &&
      debounce()) {

    mp3.play(23);       // トラック23
    currentTrack = 23;
    isPlaying = true;
    return;              // 他の処理を無効化
  }

  // 音量－
  if (digitalRead(BTN_VOL_DOWN) == LOW && debounce()) {
    if (volume > VOL_MIN) {
      volume--;
      mp3.volume(volume);
    }
  }

  // 音量＋
  if (digitalRead(BTN_VOL_UP) == LOW && debounce()) {
    if (volume < VOL_MAX) {
      volume++;
      mp3.volume(volume);
    }
  }

  // 次の曲
  if (digitalRead(BTN_NEXT) == LOW && debounce()) {
    nextTrack();
  }

  // 前の曲
  if (digitalRead(BTN_PREV) == LOW && debounce()) {
    prevTrack();
  }

  // 再生／停止
  if (digitalRead(BTN_PLAY) == LOW && debounce()) {
    if (isPlaying) {
      mp3.pause();
      isPlaying = false;
    } else {
      mp3.start();
      isPlaying = true;
    }
  }

  // 曲終了 → 次の曲
  if (mp3.available()) {
    if (mp3.readType() == DFPlayerPlayFinished) {
      nextTrack();
    }
  }
}

// チャタリング対策
bool debounce() {
  if (millis() - lastPress > debounceTime) {
    lastPress = millis();
    return true;
  }
  return false;
}

// 次の曲
void nextTrack() {
  currentTrack++;
  if (currentTrack > MAX_TRACK) currentTrack = 1;
  mp3.play(currentTrack);
  isPlaying = true;
}

// 前の曲
void prevTrack() {
  currentTrack--;
  if (currentTrack < 1) currentTrack = MAX_TRACK;
  mp3.play(currentTrack);
  isPlaying = true;
}
