#include "main.h"
#include "Cantx.h"

extern CAN_HandleTypeDef hcan;

    CAN_TxHeaderTypeDef TxHeader;
    uint8_t TxData[8];
    uint32_t TxMailbox;

// Starts all the modules, Both Tx and Rx part

void can_tx(void) {
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.StdId = 0x07;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 3;

    TxData[0] = 0x05;
		TxData[1] = 0x04 ;
    TxData[2] = 0x03 ;

    if (HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData,
                             &TxMailbox) != HAL_OK) {
        Error_Handler();
    }
}

void switch_press(void) {
    uint8_t switch_status;
    static uint8_t wait_for_falling_edge = 1;

    switch_status = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12);
    if (switch_status == 0) {
        // switch debounce delay
        HAL_Delay(25);
        switch_status = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12);
        if (switch_status == 0) {
            if (wait_for_falling_edge == 1) {
                wait_for_falling_edge = 0;
                can_tx();
            }
        }
    } else {
        wait_for_falling_edge = 1;
    }
}