/*
 * Control.c
 *
 *  Created on: Dec 13, 2026
 *      Author: yakir.zafrani
 */
#include "Control.h"
#include "gpio.h"
#include "adc.h"
#include "app_threadx.h"
#include "lvps_state.h"


TX_EVENT_FLAGS_GROUP Control_event_ptr;
TX_THREAD control_thread_cb;

void control_thread_entry(ULONG arg);

UINT App_Control_Init(VOID *memory_ptr) {

	CHAR *pointer;
	TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*) memory_ptr;

	/* Allocate the stack for communication thread  */
	if (tx_byte_allocate(byte_pool, (VOID**) &pointer, TX_APP_STACK_SIZE, TX_NO_WAIT) != TX_SUCCESS)

	{
		return TX_POOL_ERROR;
	}
	/* Create communication thread.  */
	if (tx_thread_create(&control_thread_cb, "Control thread", control_thread_entry, 0, pointer,
			 TX_APP_STACK_SIZE, TX_APP_THREAD_PRIO, TX_APP_THREAD_PREEMPTION_THRESHOLD,
			TX_APP_THREAD_TIME_SLICE, TX_APP_THREAD_AUTO_START) != TX_SUCCESS)
	{
		return TX_THREAD_ERROR;
	}

	tx_event_flags_create(&Control_event_ptr, "Control Events");
	tx_mutex_create(&state_mutex, "state", TX_INHERIT);

	return TX_SUCCESS;
}

void control_thread_entry(ULONG arg) {
	ULONG actual_flags;
	tx_mutex_get(&state_mutex,TX_WAIT_FOREVER);
    lvps_state.address = (HAL_GPIO_ReadPin(ADDR2_mc_GPIO_Port, ADDR2_mc_Pin) << 2)  | (HAL_GPIO_ReadPin(ADDR1_mc_GPIO_Port, ADDR1_mc_Pin) << 1) | (HAL_GPIO_ReadPin(ADDR0_mc_GPIO_Port, ADDR0_mc_Pin));
    tx_mutex_put(&state_mutex);

	HAL_GPIO_TogglePin(INT_LED1_GPIO_Port, INT_LED1_Pin); // FOR DEBUG

	// read input addresses and set LVPS address
	while (1)
	{

		tx_event_flags_get(&Control_event_ptr,EVT_TICK_1MS,TX_OR_CLEAR, &actual_flags,TX_WAIT_FOREVER);
		// read all ADC and set I/Os
		tx_mutex_get(&state_mutex,TX_WAIT_FOREVER);

		HAL_GPIO_WritePin(VO1_EN_M_GPIO_Port, VO1_EN_M_Pin, (GPIO_PinState)(lvps_state.enable_mask & 0x01));
		HAL_GPIO_WritePin(VO2_EN_M_GPIO_Port, VO2_EN_M_Pin, (GPIO_PinState)(lvps_state.enable_mask >> 1 & 0x01));
		HAL_GPIO_WritePin(VO3_EN_M_GPIO_Port, VO3_EN_M_Pin, (GPIO_PinState)(lvps_state.enable_mask >> 2 & 0x01));
		HAL_GPIO_WritePin(VO4_EN_M_GPIO_Port, VO4_EN_M_Pin, (GPIO_PinState)(lvps_state.enable_mask >> 3 & 0x01));
		HAL_GPIO_WritePin(VO5_EN_M_GPIO_Port, VO5_EN_M_Pin, (GPIO_PinState)(lvps_state.enable_mask >> 4 & 0x01));
		HAL_GPIO_WritePin(VO6_EN_M_GPIO_Port, VO6_EN_M_Pin, (GPIO_PinState)(lvps_state.enable_mask >> 5 & 0x01));
		HAL_GPIO_WritePin(VO7_EN_M_GPIO_Port, VO7_EN_M_Pin, (GPIO_PinState)(lvps_state.enable_mask >> 6 & 0x01));
		HAL_GPIO_WritePin(VO8_EN_M_GPIO_Port, VO8_EN_M_Pin, (GPIO_PinState)(lvps_state.enable_mask >> 7 & 0x01));

		//update outputs according to uart message / current state
		// read inputs after updating outputs
		if(HAL_GPIO_ReadPin(BTL_SHORT_MC_GPIO_Port, BTL_SHORT_MC_Pin))
		{

		}
		//  do_control_cycle();
	    tx_mutex_put(&state_mutex);

	}

}
