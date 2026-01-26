#include "main.h"

typedef struct {
    CAN_RxHeaderTypeDef RxHeader;
    uint8_t RxData[8];

    uint8_t rx_message_flag;
} can_struct_t;

extern can_struct_t myCan;
void rx_filter(void);
void can_start(void);
void can_check_for_rx(void);
