/*****************************************************************************
* File Name        : main.c
*
* Description      : This source file contains the main routine for non-secure
*                    application in the CM33 CPU
*
* Related Document : See README.md
*
*******************************************************************************
# \copyright
# (c) 2023-2025, Infineon Technologies AG, or an affiliate of Infineon
# Technologies AG.  SPDX-License-Identifier: Apache-2.0
# 
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
# 
#     http://www.apache.org/licenses/LICENSE-2.0
# 
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
*******************************************************************************/


/*******************************************************************************
* Header Files
*******************************************************************************/

#include "cybsp.h"
#include "retarget_io_init.h"

/*******************************************************************************
* Macros
*******************************************************************************/
#define BLINKY_LED_DELAY_MSEC       (1000U)

/* The timeout value in microseconds used to wait for CM55 core to be booted */
#define CM55_BOOT_WAIT_TIME_USEC    (10U)

/* App boot address for CM55 project */
#define CM55_APP_BOOT_ADDR          (CYMEM_CM33_0_m55_nvm_START + \
                                        CYBSP_MCUBOOT_HEADER_SIZE)
                                        
/* Non-secure button interrupt priority */
#define NS_ISR_PRIORITY               5u

/*******************************************************************************
* Function Prototypes
*******************************************************************************/
void ns_gpio_irq_handler(void);

/*****************************************************************************
* Function Name: Nonsec_GPIO_IRQ_Handler
******************************************************************************
* Summary:
* Non-secure interrupt handler for GPIO button. This function toggles the
* Non-secure LED.
*
* Parameters:
* none
*
* Return:
* void
*****************************************************************************/
void ns_gpio_irq_handler(void)
{
    Cy_GPIO_ClearInterrupt(CYBSP_USER_BTN2_PORT, CYBSP_USER_BTN2_PIN);
    Cy_GPIO_Inv(CYBSP_LED_RED_PORT, CYBSP_LED_RED_PIN);
}

/*******************************************************************************
* Function Name: main
********************************************************************************
* Summary:
* This is the main function of the CM33 non-secure application. 
* 
* It sets up a non-secure interrupt for non-secure button to toggle non-secure LED
* when the button is pressed.
*
* Parameters:
*  none
*
* Return:
*  int
*
*******************************************************************************/
int main(void)
{
    cy_rslt_t result = CY_RSLT_SUCCESS;

    /* Initialize the device and board peripherals. */
    result = cybsp_init();

    /* Board initialization failed. Stop program execution. */
    if (CY_RSLT_SUCCESS != result)
    {
        handle_app_error();
    }

    /* Enable global interrupts */
    __enable_irq();

    /* Initialize retarget-io middleware */
    init_retarget_io();

    /* Set non-secure interrupt */
    Cy_GPIO_ClearInterrupt(CYBSP_USER_BTN2_PORT, CYBSP_USER_BTN2_PIN);
    
    NVIC_ClearPendingIRQ(CYBSP_USER_BTN2_IRQ);
    
    NVIC_SetVector(CYBSP_USER_BTN2_IRQ, (uint32_t)ns_gpio_irq_handler);
    
    NVIC_SetPriority(CYBSP_USER_BTN2_IRQ, NS_ISR_PRIORITY);

    NVIC_EnableIRQ(CYBSP_USER_BTN2_IRQ);

    /* \x1b[2J\x1b[;H - ANSI ESC sequence for clear screen */
    printf("\x1b[2J\x1b[;H");

    printf("******** "
           "PSOC Edge MCU: Secure Non-secure GPIO Application "
           "******** \r\n\n");

    printf("Press USER BTN 1 to toggle Secure LED (Green)\r\n\n");
    printf("Press USER BTN 2 to toggle Non-secure LED (Red)\r\n\n");


    /* Enable CM55. */
    /* CM55_APP_BOOT_ADDR must be updated if CM55 memory layout is changed.*/
    Cy_SysEnableCM55(MXCM55, CM55_APP_BOOT_ADDR, CM55_BOOT_WAIT_TIME_USEC);

    for(;;)
    {

    }
}

/* [] END OF FILE */
