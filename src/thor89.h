#pragma once
#include "module_base.h"
#include <Arduino.h>

class Thor89 : public ModuleBase {
public:
    void Init();
    void SendIndexCmd(uint8_t index);
private:
    void writeRegister(uint32_t cmd);

    static const uint8_t seqLen = 6;
    uint32_t initSeq[seqLen] = {
        0x00580005,
        0x0080802C,
        0x000004B3,
        0x00068F42,
        0x08008011,
        0x075D8008
    };
};
