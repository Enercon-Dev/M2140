/*
 * lvps_state.c
 *
 *  Created on: Dec 14, 2026
 *      Author: yakir.zafrani
 */


#include "lvps_state.h"

lvps_state_t lvps_state;
TX_MUTEX     state_mutex;

void lvps_state_init(void)
{
    lvps_state = (lvps_state_t){0};
    tx_mutex_create(&state_mutex, "state", TX_INHERIT);
}
