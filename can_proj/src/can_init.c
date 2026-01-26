
#include "sdk_project_config.h"
#include "s32_core_cm4.h"

void delay_ms(uint32_t ms)
{
    /* Simple software delay using SysTick */
    uint32_t i, j;
    for (i = 0; i < ms; i++)
    {
        for (j = 0; j < 7000; j++) {
            __asm("NOP");
        }
    }
}

void can_init(int b){


    /* Create CAN message with 3 bytes */
    can_message_t txMsg;
    txMsg.id = 0x07;        // Standard CAN ID
    txMsg.length = 3;        // 3 bytes of data
    txMsg.cs = 0U;           // Not used in polling mode

    txMsg.data[0] = b;
    txMsg.data[1] = 0x22;
    txMsg.data[2] = 0x33;
    /* Send CAN message */
            CAN_Send(&can_pal1_instance, 0, &txMsg);

            /* Wait for transmission complete */
            while (CAN_GetTransferStatus(&can_pal1_instance, 0) == STATUS_BUSY);

            /* 1 second delay */
            delay_ms(1000);
}
