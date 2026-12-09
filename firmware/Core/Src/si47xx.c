#include "si47xx_regs.h"
#include "si47xx.h"

#include <stdint.h>

static void read_reg(uint8_t reg, uint8_t *args, uint8_t *buf, uint16_t args_len, uint16_t buf_len);
static void write_reg(uint8_t reg, uint8_t *buf, uint16_t len);
static uint8_t write_cmd(uint8_t reg, uint8_t *buf, uint16_t len);
static bool read_bit(uint8_t value, uint8_t bit);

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
	uint8_t buf = 0b00000100;

	buf &= ~(1u << 3);
	buf |= (dir << 3);

	return write_cmd(FM_SEEK_START, &buf, 1);
}

uint16_t si47xx_fm_seek_status(si47xx_h *handle) {
	uint8_t args = 0x00; // Keep default args
	uint8_t buf[3];

	read_reg(FM_RSQ_STATUS, &args, buf, 1, 3);

	if (read_bit(buf[0], 0))
		return SI47XX_SEEK_NOT_VALID;

	// Return current channel if seek finished
	return (buf[2] >> 8) | buf[1];
}

static void read_reg(uint8_t reg, uint8_t *args, uint8_t *buf, uint16_t args_len, uint16_t buf_len) {
	uint8_t addr_buf[2];
	addr_buf[0] = SI47XX_ADDR | READ;
	addr_buf[1] = reg;

	si47xx_hal_write(addr_buf, 2);
	si47xx_hal_write(args, args_len);
	si47xx_hal_read(buf, buf_len);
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

static bool read_bit(uint8_t value, uint8_t bit) {
	return (value >> bit) & 0x01;
}
