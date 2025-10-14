[Click here](../README.md) to view the README.

## Design and implementation

This is a simple code example which shows how to set up GPIO as secure and non-secure to get inputs from user button and drive LEDs. This example has a three project structure:

**proj_cm33_s**: In this project, a GPIO pin (USER_BTN1) is set up as a secure input and LED2 (Green LED) is set as a secure LED. When the user button is pressed, a secure interrupt is generated that toggles the secure LED. The LED and user button pins are set as secure with device configurator.

**proj_cm33_ns**: In this project, a GPIO pin (USER_BTN2) is set up as a non-secure input and LED1 (Red LED) is set as a non-secure LED. When the user button is pressed, a non-secure interrupt is triggered, toggling the state of the LED. The LED and user button pins are set as non-secure with device configurator.

**proj_cm55**: This is M55 non-secure project. The CM55 application runs from External Flash and just puts the CPU to deepsleep.

**Table 1. Application projects**

Project | Description
--------|------------------------
*proj_cm33_s* | Project for CM33 secure processing environment (SPE)
*proj_cm33_ns* | Project for CM33 non-secure processing environment (NSPE)
*proj_cm55* | CM55 project

<br>

In this code example, at device reset, the secure boot process starts from the ROM boot with the secure enclave (SE) as the root of trust (RoT). From the secure enclave, the boot flow is passed on to the system CPU subsystem where the secure CM33 application starts. After all necessary secure configurations, GPIO configuration for button and LED and secure interrupt is configured and the flow is passed on to the non-secure CM33 application where non-secure interrupt is configured. It then enables the CM55 core using the `Cy_SysEnableCM55()` function and the CM55 core is subsequently put to DeepSleep mode.

In the CM33 non-secure application, the retarget-io middleware is configured to use the debug UART. The debug UART prints a message (as shown in [Terminal output on program startup](../images/s_ns_gpio_logs.png)) on the terminal emulator, the onboard KitProg3 acts the USB-UART bridge to create the virtual COM port. The example is now ready to process the inputs from secure and non-secure user button and toggle secure and non-secure LEDs.

<br>
