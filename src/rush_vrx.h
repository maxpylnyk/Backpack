#pragma once

#include "module_base.h"
//#include <Arduino.h>

#if ENABLE_DISPLAY
    #include <TM1650.h>
#endif

#define MAX_DIGITS 20

typedef enum {
	_3G3,
	_5G8,
	_6G,
	_7G2
} range_t;

class RUSH_VRX : public ModuleBase {
public:
    void Init();
    void SendIndexCmd(uint8_t index);

private:
#if ENABLE_DISPLAY
    TM1650* display;
#endif
	//bool firstChange = true;
    //uint8_t prevChnl = UINT8_MAX;
	const uint32_t dly = 23;
	uint32_t PllReg1, PllReg2, PllReg3;
    //const uint32_t dlyWord = dly * 2;
    //const uint32_t dlySeq2 = 127;
    //const uint32_t dlySeq3 = 98;
    //const uint32_t dlyInit = 256 - dly;

	void Spi_Nop(uint8_t uT);
	uint32_t convert(uint32_t *tab);
	void multiply_to_array(int *num, int factor, uint32_t *result);
	void Init_80B();
	void setFreq(uint32_t Freq);
	uint32_t SPI_WriteReg(uint8_t Addr, uint32_t value);
	uint32_t SPI_ReadReg(uint8_t Addr);
	void write_reg_bit(uint32_t addr, uint32_t endBit, uint32_t startBit, uint32_t value);
	uint32_t read_reg_bit(uint32_t addr, uint32_t endbit, uint32_t startbit);

protected:
	range_t range = _7G2;
};
