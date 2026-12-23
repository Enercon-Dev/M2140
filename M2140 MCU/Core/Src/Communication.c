/*
 * Communication.c
 *
 *  Created on: Dec 13, 2026
 *      Author: yakir.zafrani
 */
#include "usart.h"
#include "app_threadx.h"
#include "Communication.h"
#include "lvps_state.h"
#include <stdio.h>

#define RX_BUF_SIZE     3
#define TX_BUF_SIZE     10
#define TX_UART_FLAG_TX_CPLT 0x01
#define TX_UART_FLAG_RX_CPLT 0x02
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
TX_EVENT_FLAGS_GROUP Communication_event_ptr;
HAL_StatusTypeDef a;
TX_THREAD comm_thread_cb;
TX_QUEUE rx_frame_queue;
ULONG rx_frame_queue_storage[16];   // 16 ULONGs = 4 messages of 4 ULONGs each

static uint8_t  rx_buf[RX_BUF_SIZE];   // Double buffer
static uint8_t  rx_active_buf = 0;

typedef struct {
	uint8_t *buf;
	uint16_t len;
	uint32_t timestamp;
	uint32_t _pad;                     // pad to multiple of ULONG
} rx_frame_t;                      // Must be 4 ULONGs (16 bytes) to match below

int __io_putchar(int ch);
int __io_getchar(void);
void UartInit(void);
void comm_thread_entry(ULONG arg);
void UartSendMessage( uint8_t *buf, uint16_t len);
uint8_t calcChecksum(uint8_t* msg, uint8_t len);


UINT App_Communication_Init(VOID *memory_ptr) {
	CHAR *pointer;
	TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*) memory_ptr;

	/* Allocate the stack for communication thread  */
	if (tx_byte_allocate(byte_pool, (VOID**) &pointer, TX_COMM_STACK_SIZE,TX_NO_WAIT) != TX_SUCCESS)
	{
		return TX_POOL_ERROR;
	}
	/* Create communication thread.  */
	if (tx_thread_create(&comm_thread_cb, "Communication thread", comm_thread_entry, 0, pointer,
			TX_COMM_STACK_SIZE, TX_APP_THREAD_PRIO, TX_APP_THREAD_PREEMPTION_THRESHOLD,
			TX_APP_THREAD_TIME_SLICE, TX_APP_THREAD_AUTO_START) != TX_SUCCESS)
	{
		return TX_THREAD_ERROR;
	}

	tx_event_flags_create(&Communication_event_ptr, "Communication Flags");

	if (tx_queue_create(&rx_frame_queue, "Rx Msg queue", 1, pointer,
			sizeof(rx_frame_queue_storage)) != TX_SUCCESS)
	{
		return TX_QUEUE_ERROR;
	}

	return TX_SUCCESS;
}

void comm_thread_entry(ULONG arg) {
	uint8_t rcvData[RX_BUF_SIZE];
	uint8_t response[TX_BUF_SIZE];
	UartInit();

	while (1)
	{
			// 1. Wait on queue — zero CPU until frame arrives
			tx_queue_receive(&rx_frame_queue, rcvData, TX_WAIT_FOREVER);

			if(rcvData[0] != lvps_state.address)
			{
				//printf("Wrongs LVPS Address\n");
				continue;
			}

			uint8_t checksum = 	calcChecksum(rcvData, sizeof(rcvData));
			if(checksum != rcvData[2])
			{
				//printf("Bad checksum\n");
				continue;
			}
//			// 3. Grab shared state briefly
			tx_mutex_get(&state_mutex, TX_WAIT_FOREVER);
			lvps_state.enable_mask = rcvData[3];
			tx_mutex_put(&state_mutex);
		    HAL_UART_Receive_IT(&huart1, rx_buf, RX_BUF_SIZE);


			// TODO:wait for event / semaphore here - once all enables received and finished reading ADC + I/Os, send the response message
			//UartSendMessage(response, sizeof(response));
	}

}

void UartInit(void)
{
    // Enable USART IDLE interrupt — DMA handles the bytes themselves
   // __HAL_UART_ENABLE_IT(&huart1, UART_IT_IDLE);

    // Start DMA-driven receive into buffer A
    HAL_UART_Receive_IT(&huart1, rx_buf, RX_BUF_SIZE);

}
void UartSendMessage( uint8_t *buf, uint16_t len)
{
    HAL_UART_Transmit_DMA(&huart1, buf, len);
}

extern void UartDataRcv_cbk(void)
{
	uint8_t data = huart1.Instance->RDR & 0xFFU;
 	tx_queue_send(&rx_frame_queue, &data, TX_NO_WAIT);

}
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    tx_event_flags_set(&Communication_event_ptr,TX_UART_FLAG_TX_CPLT,TX_OR);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	tx_event_flags_set(&Communication_event_ptr,TX_UART_FLAG_RX_CPLT,TX_OR);
 	tx_queue_send(&rx_frame_queue, rx_buf, TX_NO_WAIT);
    HAL_UART_Receive_IT(&huart1, rx_buf, RX_BUF_SIZE);
}

uint8_t calcChecksum(uint8_t* msg, uint8_t len)
{
 uint8_t sum = 0;
 for(int i = 0; i < len ;i++)
 {
	 sum+= msg[i];
 }
 return (uint8_t)(~sum + 1);
}

int __io_putchar(int ch)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}
