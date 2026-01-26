#include "sdk_project_config.h"
#include "s32_core_cm4.h"
#include "can_init.h"

int main(void)
{
    /* Initialize clocks and pins */
    CLOCK_DRV_Init(&clockMan1_InitConfig0);
    PINS_DRV_Init(NUM_OF_CONFIGURED_PINS0, g_pin_mux_InitConfigArr0);

    /* Enable PORTC and PORTD clock */
    PCC->PCCn[PCC_PORTC_INDEX] |= PCC_PCCn_CGC_MASK;
    PCC->PCCn[PCC_PORTD_INDEX] |= PCC_PCCn_CGC_MASK;

    // Configure PTC12 and PTC13 as GPIO inputs (Switches)
    PORTC->PCR[12] = PORT_PCR_MUX(1) | PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;
    PORTC->PCR[13] = PORT_PCR_MUX(1) | PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;
    PTC->PDDR &= ~(1 << 12); // Input
    PTC->PDDR &= ~(1 << 13); // Input

    // Configure PTD15 as GPIO output (LED)
    PORTD->PCR[15] = PORT_PCR_MUX(1);
    PTD->PDDR |= (1 << 15); // Output
    PTD->PCOR |= (1 << 15); // LED off

    CAN_Init(&can_pal1_instance, &can_pal1_Config0);

        /* Configure TX buffer (Mailbox 0) */
        can_buff_config_t txConfig = {
            .enableFD = false,
            .enableBRS = false,
            .fdPadding = 0U,
            .idType = CAN_MSG_ID_STD,
            .isRemote = false
        };
        CAN_ConfigTxBuff(&can_pal1_instance, 0, &txConfig);
        int last_state = 1;

        while (1)
        {
            int switch_state = (PTC->PDIR & (1 << 10)) ? 1 : 0;

            if (switch_state != last_state)
            {
                last_state = switch_state;

                if (switch_state == 0)
                {
                    can_init(0x00);             // Send ON
                    PTD->PCOR |= (1 << 15);     // LED ON
                }
                else
                {
                    can_init(0x01);             // Send OFF
                    PTD->PSOR |= (1 << 15);     // LED OFF
                }
            }
        }


    return 0;
}
