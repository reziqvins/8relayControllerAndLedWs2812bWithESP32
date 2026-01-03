bool relayStates[8] = {false};
int relayPins[8] = {RELAY_PIN_1, RELAY_PIN_2, RELAY_PIN_3, RELAY_PIN_4, RELAY_PIN_5, RELAY_PIN_6, RELAY_PIN_7, RELAY_PIN_8};

void setupRelays() {
  for(int i=0; i<8; i++) {
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], HIGH); 
  }
}

void toggleRelay(int num, bool state) {
  relayStates[num] = state;
  digitalWrite(relayPins[num], state ? LOW : HIGH);
}