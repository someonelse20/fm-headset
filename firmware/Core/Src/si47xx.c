#include "si47xx_regs.h"
#include "si47xx.h"

#include <stdint.h>

static void read_reg(uint8_t reg, uint8_t *buf, uint16_t len);
static void write_reg(uint8_t reg, uint8_t *buf, uint16_t len);
static uint8_t write_cmd(uint8_t reg, uint8_t *buf, uint16_t len);

void si47xx_power_up(si47xx_h *handle) {
	uint8_t buf[2];
	buf[0] = 0x00;
	buf[1] = 0x05; // Enable analog outpus

	write_reg(POWER_UP, buf, 2);

	si47xx_sleep_ms(500);
}

uint8_t si47xx_power_down(si47xx_h *handle) {
	// Pass empty pointer as command takes no args
	return write_cmd(POWER_DOWN, 0x00, 0);
}

uint8_t si47xx_fm_freq(si47xx_h *handle, uint16_t freq) {
	uint8_t buf[3];
	buf[0] = 0x00;
	buf[1] = (freq >> 8) & 0xFF;
	buf[2] = freq & 0xFF;

	return write_cmd(FM_TUNE_FREQ, buf, 3);
}

uint8_t si47xx_fm_seek_start(si47xx_h *handle, bool dir) {
	uint8_t buf = 0x100;
	if (dir) {
		buf |= 0x0100;
	} else {
		buf &= 0xFEFF;
	}

	return write_cmd(FM_SEEK_START, &buf, 1);
}

uint8_t si47xx_fm_seek_status(si47xx_h *handle) {

}

static void read_reg(uint8_t reg, uint8_t *buf, uint16_t len) {
	uint8_t addr_buf[2];
	addr_buf[0] = SI47XX_ADDR | READ;
	addr_buf[1] = reg;

	si47xx_hal_write(addr_buf, 2);
	si47xx_hal_read(buf, len);
}

static void write_reg(uint8_t reg, uint8_t *buf, uint16_t len) {
	uint8_t addr_buf[2];
	addr_buf[0] = SI47XX_ADDR | WRITE;
	addr_buf[1] = reg;

	si47xx_hal_write(addr_buf, 2);
	if (len > 0)
		si47xx_hal_write(buf, len);
}

static uint8_t write_cmd(uint8_t reg, uint8_t *buf, uint16_t len) {
	uint8_t status_buf;

	write_reg(reg, buf, len);
	si47xx_hal_read(&status_buf, 1);

	return SI47XX_OK;
}

