/*
 * Communication.c
 *
 *  Created on: Dec 13, 2026
 *      Author: yakir.zafrani
 */
#include "Communication.h"
#include "usart.h"
#include "app_threadx.h"

#define TX_UART_FLAG_TX_CPLT 0x01
#define TX_UART_FLAG_RX_CPLT 0x02
TX_EVENT_FLAGS_GROUP Communication_event_ptr;

TX_THREAD comm_thread_cb;
TX_QUEUE rx_frame_queue;
ULONG rx_frame_queue_storage[16];   // 16 ULONGs = 4 messages of 4 ULONGs each

typedef struct {
	uint8_t *buf;
	uint16_t len;
	uint32_t timestamp;
	uint32_t _pad;                     // pad to multiple of ULONG
} rx_frame_t;                      // Must be 4 ULONGs (16 bytes) to match below

int __io_putchar(int ch);
int __io_getchar(void);

void comm_thread_entry(ULONG arg);

UINT App_Communication_Init(VOID *memory_ptr) {
	CHAR *pointer;
	TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*) memory_ptr;

	/* Allocate the stack for communication thread  */
	if (tx_byte_allocate(byte_pool, (VOID**) &pointer, TX_COMM_STACK_SIZE,
			TX_NO_WAIT) != TX_SUCCESS) {
		return TX_POOL_ERROR;
	}
	/* Create communication thread.  */
	if (tx_thread_create(&comm_thread_cb, "Communication thread", comm_thread_entry, 0, pointer,
			TX_COMM_STACK_SIZE, TX_APP_THREAD_PRIO, TX_APP_THREAD_PREEMPTION_THRESHOLD,
			TX_APP_THREAD_TIME_SLICE, TX_APP_THREAD_AUTO_START) != TX_SUCCESS) {
		return TX_THREAD_ERROR;
	}

	tx_event_flags_create(&Communication_event_ptr, "Communication Flags");

	if (tx_queue_create(&rx_frame_queue, "Rx Msg queue", 1, pointer,
			sizeof(rx_frame_queue_storage)) != TX_SUCCESS) {
		return TX_QUEUE_ERROR;
	}

	return TX_SUCCESS;
}

void comm_thread_entry(ULONG arg) {

	while (1) {
		rx_frame_t frame;
		if (tx_queue_receive(&rx_frame_queue, &frame,TX_WAIT_FOREVER) == TX_SUCCESS)
		{
			//process_frame(&frame);
		}
	}

}


