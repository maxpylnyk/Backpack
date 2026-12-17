#include "thor89.h"

void Thor89::writeRegister(uint32_t cmd) {
    digitalWrite(PIN_CLK, LOW);
    digitalWrite(PIN_CS, LOW);
    delayMicroseconds(2);

    for (int8_t i = 31; i >= 0; i--) {
        digitalWrite(PIN_MOSI, (cmd >> i) & 1U);
        digitalWrite(PIN_CLK, HIGH);
        delayMicroseconds(5);
        digitalWrite(PIN_CLK, LOW);
        digitalWrite(PIN_CLK, LOW);
    }
    digitalWrite(PIN_CS, HIGH);
    delayMicroseconds(2);
}

void Thor89::Init() {
    pinMode(PIN_MOSI, OUTPUT);
    pinMode(PIN_CLK, OUTPUT);
    pinMode(PIN_CS, OUTPUT);
    digitalWrite(PIN_MOSI, HIGH);
    digitalWrite(PIN_CLK, HIGH);
    digitalWrite(PIN_CS, HIGH);
    delay(386);

    for (uint8_t i = 0; i < seqLen; i++) {
        writeRegister(initSeq[i]);
    }
}

void Thor89::SendIndexCmd(uint8_t index) {
    uint16_t f = (table9G[index] - 480) / 4;
    uint32_t cmd = 0x8008 | f << 16;
    writeRegister(cmd);
}
