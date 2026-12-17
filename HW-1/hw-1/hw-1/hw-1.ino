#include "hw1.h"

hw1::RawButton     btn_raw(hw1::IN_BUTTON_NO_BOUNCE, LOW);
hw1::TriggerButton btn_trig(hw1::IN_BUTTON_TRIGGER, HIGH);
hw1::SelectMode    btn_mode(hw1::IN_BUTTON_MODE, 50, 2);

hw1::BaseButton* current_button = &btn_raw;

void setup() 
{
  Serial.begin(115200);
  
  pinMode(hw1::OUT_LED, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(hw1::OUT_LED, LOW);
  digitalWrite(LED_BUILTIN, LOW);

  btn_raw.make();
  btn_raw.set_callback([]() {
    digitalWrite(hw1::OUT_LED, btn_raw.is_pressed() ? HIGH : LOW);
    Serial.println(current_button->is_pressed() ? 1 : 0);
  });

  btn_trig.make();
  btn_trig.set_callback([]() {
    digitalWrite(hw1::OUT_LED, btn_trig.is_pressed() ? HIGH : LOW);
    Serial.println(current_button->is_pressed() ? 1 : 0);
  });

  btn_mode.make();
  btn_mode.set_callback([]() {
    digitalWrite(hw1::OUT_LED, LOW);
    switch (btn_mode.get_mode())
    {
      case 0:
        current_button = &btn_raw;
        digitalWrite(LED_BUILTIN, LOW);
        Serial.println(F("-------------------------"));
        Serial.println(F("Режим 0: без антидребезга"));
        Serial.println(F("-------------------------"));
        break;

      case 1:
        current_button = &btn_trig;
        digitalWrite(LED_BUILTIN, HIGH);
        Serial.println(F("-------------------------"));
        Serial.println(F("Режим 1: триггер Шмитта"));
        Serial.println(F("-------------------------"));
        break;
    }
  });
}

void loop() 
{
  btn_mode.scan();
  current_button->scan();
}
