#include "main.h"
#include "RX.h"

extern CAN_HandleTypeDef hcan;

can_struct_t myCan;

uint8_t led_status = 0;

					uint8_t First;
					uint8_t Second;
					uint8_t Third;
// Starts all the modules, Both Tx and Rx part
void can_start(void) {
    /* IMPORTANT NOTE
            The following line has to be copied into stm32f1xx_hal_can.c file
            before the comment // Wait initialisation acknowledge
            else, HAL_CAN_Init will hang...

            CLEAR_BIT(hcan->Instance->MCR, CAN_MCR_SLEEP);
    */

    rx_filter();

    HAL_CAN_Start(&hcan);

    // Enable Rx interrupts.
    if (HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING) !=
        HAL_OK) {
        Error_Handler();
    }
}

void rx_filter(void) {
    CAN_FilterTypeDef sFilterConfig;

    sFilterConfig.FilterBank = 0;
    sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
    sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
    sFilterConfig.FilterIdHigh = 0x0000;
    sFilterConfig.FilterIdLow = 0x0000;
    sFilterConfig.FilterMaskIdHigh = 0x0000;
    sFilterConfig.FilterMaskIdLow = 0x0000;
    sFilterConfig.FilterFIFOAssignment = CAN_RX_FIFO0;
    sFilterConfig.FilterActivation = ENABLE;
    sFilterConfig.SlaveStartFilterBank = 0;

    if (HAL_CAN_ConfigFilter(&hcan, &sFilterConfig) != HAL_OK) {
        /* Filter configuration Error */
        Error_Handler();
    }
    // init Rx flag to 0;
    myCan.rx_message_flag = 0;
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan) {
    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &myCan.RxHeader,
                             myCan.RxData) != HAL_OK) {
        Error_Handler();
    } else {
        myCan.rx_message_flag = 1;
    }
}

void can_check_for_rx(void) {
    if (myCan.rx_message_flag == 1) {

        // message received, take action here...
        if (myCan.RxHeader.StdId == 0x07) {
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, myCan.RxData[0]);
					First=myCan.RxData[0];
					Second=myCan.RxData[1];
					Third=myCan.RxData[2];
			
        }
				myCan.rx_message_flag = 0;
    }
}
