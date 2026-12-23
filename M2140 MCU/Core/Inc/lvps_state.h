/*
 * lvps_state.h
 *
 *  Created on: Dec 14, 2026
 *      Author: yakir.zafrani
 */

#ifndef INC_LVPS_STATE_H_
#define INC_LVPS_STATE_H_

#pragma once
#include "tx_api.h"
#include <stdint.h>

typedef struct {
    uint8_t  address;         // from ADDR0..2 pins
    uint16_t serial_number;
    int8_t   temp[3];         // signed °C
    uint8_t  enable_mask;     // from RS485 (updated by comm_thread)
    uint8_t  on_off;          // from GPIO (updated by control_thread
    uint8_t  vx_ok;           // bitmap of V_OK
    uint8_t  temp_ok;         // bitmap of T_OK
    uint8_t  flags;           // battle_short, input_ok, output_ok
} lvps_state_t;

extern lvps_state_t lvps_state;
extern TX_MUTEX     state_mutex;

void lvps_state_init(void);

#endif /* INC_LVPS_STATE_H_ */
