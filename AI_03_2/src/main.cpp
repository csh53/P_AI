#include <Arduino.h>            // ✅ 반드시 포함해야 기본 함수 사용 가능
#include "model.h"              // ✅ Colab에서 만든 TFLite 모델 헤더
#include <tflm_esp32.h>         // ✅ ESP32용 TensorFlow Lite Micro 런타임
#include <eloquent_tinyml.h>    // ✅ TinyML 인터페이스


#define INPUTS 3
#define OUTPUTS 1
#define ARENA_SIZE 2000
#define LED1 13
#define LED2 12
#define LED3 14
#define LED4 15

// TinyML 객체 선언
Eloquent::TF::Sequential<INPUTS, ARENA_SIZE> model;

// 정규화용 평균
float means[INPUTS] = {
  940.13144, 18.32180, 1.02866
};

// 정규화용 표준편차
float stds[INPUTS] = {
  259.00688, 8.57175, 0.39419
};

// 테스트 입력값 (정규화 전)
float input_raw_set[][INPUTS] = {
  {960, 22.5, 0.98},    // 예시 1
  {800, 16.0, 0.70},    // 예시 2
  {1200, 40.0, 2.00}    // 예시 3
};

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("__MULTI-INPUT TINYML START__");

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);

  // 모델 설정
  model.setNumInputs(INPUTS);
  model.setNumOutputs(OUTPUTS);

  // 필요한 연산자 등록
  model.resolver.AddFullyConnected();
  model.resolver.AddRelu();
  model.resolver.AddDequantize();
  model.resolver.AddReshape();

  // 모델 로딩
  while (!model.begin(model_tflite).isOk()) {
    Serial.println(model.exception.toString());
    delay(500);
  }

  Serial.println("✅ Model successfully loaded.");
}

void blinkAllLEDs() {
  digitalWrite(LED1, HIGH);
  digitalWrite(LED2, HIGH);
  digitalWrite(LED3, HIGH);
  digitalWrite(LED4, HIGH);
  delay(100);  // ON
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);
  digitalWrite(LED4, LOW);
  delay(100);  // OFF
}

void loop() {
  for (int c = 0; c < sizeof(input_raw_set) / sizeof(input_raw_set[0]); c++) {
    float input[INPUTS];

    // 정규화 처리
    for (int i = 0; i < INPUTS; i++) {
      input[i] = (input_raw_set[c][i] - means[i]) / stds[i];
    }

    // 추론
    if (!model.predict(input).isOk()) {
      Serial.println(model.exception.toString());
      continue;
    }

    // 결과 출력
    Serial.print("🧪 Case ");
    Serial.print(c);
    Serial.print(" → Predicted C6H6: ");
    Serial.println(model.output(0), 2);
    blinkAllLEDs();
  }

  Serial.println("---- END OF BATCH ----");
  delay(2000);
}