/*
 * Control.c
 *
 *  Created on: Dec 13, 2026
 *      Author: yakir.zafrani
 */
#include "Control.h"
#include "gpio.h"
#include "app_threadx.h"

#define EVT_TICK_1MS   (0)
#define EVT_ADC_DONE   (1)
#define EVT_FAULT      (2)
#define EVT_BTL_SHORT  (3)
TX_EVENT_FLAGS_GROUP Control_event_ptr;

TX_THREAD control_thread_cb;

void control_thread_entry(ULONG arg);

UINT App_Control_Init(VOID *memory_ptr)
{
	 CHAR *pointer;
		  TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;

		   /* Allocate the stack for communication thread  */
		   if (tx_byte_allocate(byte_pool, (VOID**) &pointer,
		                        TX_APP_STACK_SIZE, TX_NO_WAIT) != TX_SUCCESS)
		   {
		     return TX_POOL_ERROR;
		   }
		   /* Create communication thread.  */
		   if (tx_thread_create(&control_thread_cb, "Control thread", control_thread_entry, 0, pointer,
				   TX_CTRL_STACK_SIZE, TX_APP_THREAD_PRIO, TX_APP_THREAD_PREEMPTION_THRESHOLD,
		                        TX_APP_THREAD_TIME_SLICE, TX_APP_THREAD_AUTO_START) != TX_SUCCESS)
		   {
		     return TX_THREAD_ERROR;
		   }

		   tx_event_flags_create(&Control_event_ptr, "Control Events");


		   return TX_SUCCESS;
}

void control_thread_entry(ULONG arg)
{

	while(1)
	{

	}

}
