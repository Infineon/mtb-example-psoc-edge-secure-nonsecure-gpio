/*****************************************************************************
* File Name        : main.c
*
* Description      : This source file contains the main routine for secure
*                    application in the CM33 CPU
*
* Related Document : See README.md
*
*******************************************************************************
* (c) 2023-2025, Infineon Technologies AG, or an affiliate of Infineon
* Technologies AG. All rights reserved.
* This software, associated documentation and materials ("Software") is
* owned by Infineon Technologies AG or one of its affiliates ("Infineon")
* and is protected by and subject to worldwide patent protection, worldwide
* copyright laws, and international treaty provisions. Therefore, you may use
* this Software only as provided in the license agreement accompanying the
* software package from which you obtained this Software. If no license
* agreement applies, then any use, reproduction, modification, translation, or
* compilation of this Software is prohibited without the express written
* permission of Infineon.
* 
* Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
* IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
* INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
* THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
* SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
* Infineon reserves the right to make changes to the Software without notice.
* You are responsible for properly designing, programming, and testing the
* functionality and safety of your intended application of the Software, as
* well as complying with any legal requirements related to its use. Infineon
* does not guarantee that the Software will be free from intrusion, data theft
* or loss, or other breaches ("Security Breaches"), and Infineon shall have
* no liability arising out of any Security Breaches. Unless otherwise
* explicitly approved by Infineon, the Software may not be used in any
* application where a failure of the Product or any consequences of the use
* thereof can reasonably be expected to result in personal injury.
*******************************************************************************/

/*******************************************************************************
* Header Files
*******************************************************************************/
#include "cybsp.h"

/*****************************************************************************
* Macros
******************************************************************************/
#define CM33_NS_APP_BOOT_ADDR      (CYMEM_CM33_0_m33_nvm_START + CYBSP_MCUBOOT_HEADER_SIZE)

/* Secure button interrupt priority */
#define S_ISR_PRIORITY                    3u

/*****************************************************************************
* Function Prototypes
*****************************************************************************/
void s_gpio_irq_handler(void);

/*****************************************************************************
* Function Definition
*****************************************************************************/

/*****************************************************************************
* Function Name: Sec_GPIO_IRQ_Handler
******************************************************************************
* Summary:
* Secure interrupt handler for GPIO button. This function toggles the Secure
* LED.
*
* Parameters:
* none
*
* Return:
* void
*****************************************************************************/
void s_gpio_irq_handler(void)
{
    Cy_GPIO_ClearInterrupt (CYBSP_USER_BTN1_PORT, CYBSP_USER_BTN1_PIN);
    Cy_GPIO_Inv(CYBSP_LED_GREEN_PORT, CYBSP_LED_GREEN_PIN);
}


/*****************************************************************************
* Function Name: main
******************************************************************************
* Summary:
* This is the main function of the CM33 secure application.
*
* It sets up a secure/non-secure button to take a input and secure-non-secure
* LED. It also set up secure interupt to toggle secure when secure button is
* pressed.
*
* Parameters:
*  none
*
* Return:
*  Does not return
*****************************************************************************/
int main(void)
{
    uint32_t ns_stack;
    cy_cmse_funcptr NonSecure_ResetHandler;
    cy_rslt_t result;

    /* Set up internal routing, pins, and clock-to-peripheral connections */
    result = cybsp_init();

    /* Board initialization failed. Stop program execution */
    if (CY_RSLT_SUCCESS != result)
    {
        /* Disable all interrupts. */
        __disable_irq();

        CY_ASSERT(0);
        
        /* Infinite loop */
        while(true);

    }

    /* Enable global interrupts */
    __enable_irq();
    
    /* Set secure interrupt */
    Cy_GPIO_ClearInterrupt (CYBSP_USER_BTN1_PORT, CYBSP_USER_BTN1_PIN);
    
    NVIC_ClearPendingIRQ(CYBSP_USER_BTN1_IRQ);
    
    NVIC_SetVector(CYBSP_USER_BTN1_IRQ, (uint32_t)s_gpio_irq_handler);
    
    NVIC_SetPriority(CYBSP_USER_BTN1_IRQ, S_ISR_PRIORITY);

    NVIC_EnableIRQ(CYBSP_USER_BTN1_IRQ);

    ns_stack = (uint32_t)(*((uint32_t*)CM33_NS_APP_BOOT_ADDR));
    __TZ_set_MSP_NS(ns_stack);
    
    NonSecure_ResetHandler = (cy_cmse_funcptr)(*((uint32_t*)(CM33_NS_APP_BOOT_ADDR + 4)));

    /* Start non-secure application */
    NonSecure_ResetHandler();

    for (;;)
    {
    }
}

/* [] END OF FILE */