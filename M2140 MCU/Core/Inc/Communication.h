/*
 * Communication.h
 *
 *  Created on: Dec 13, 2026
 *      Author: yakir.zafrani
 */

#ifndef INC_COMMUNICATION_H_
#define INC_COMMUNICATION_H_

#include "tx_api.h"


#define TX_COMM_STACK_SIZE 4096
#define LVPS_CMD_FRAME_SIZE 3

void UartDataRcv_cbk();
UINT App_Communication_Init(VOID *memory_ptr);

#endif /* INC_COMMUNICATION_H_ */
