#ifndef SI47XX_H
#define SI47XX_H

#include <stdbool.h>
#include <stdint.h>

#define SI47XX_ADDR 0x21

enum SI47XX_STATUS{
	SI47XX_OK,
	SI47XX_SEEK_NOT_VALID,
}; 

typedef struct {
	uint8_t addr;
} si47xx_h;

void si47xx_power_up(si47xx_h *handle);

uint8_t si47xx_power_down(si47xx_h *handle);

uint8_t si47xx_fm_freq(si47xx_h *handle, uint16_t freq);

uint8_t si47xx_fm_seek_start(si47xx_h *handle, bool dir);

uint16_t si47xx_fm_seek_status(si47xx_h *handle);

/* Externally defined functions */

uint8_t si47xx_hal_read(uint8_t *buf, uint16_t len);

uint8_t si47xx_hal_write(uint8_t *buf, uint16_t len);

void si47xx_sleep_ms(uint64_t ms);

#endif
