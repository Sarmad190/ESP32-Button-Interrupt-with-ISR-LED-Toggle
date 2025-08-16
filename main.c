#include<stdio.h>
#include"freertos/FreeRTOS.h"
#include"freertos/task.h"
#include"driver/gpio.h"


//Defining Pins

#define led_pin GPIO_NUM_2
#define button_pin GPIO_NUM_4
#define led_on 1
#define led_off 0


volatile bool led_state=false;

//Fuction for Interrup Service Routine

void IRAM_ATTR isr_handler (void*arg){
    led_state=!led_state;
    gpio_set_level(led_pin,led_state);



}

//Main Function 
void app_main (void){
    gpio_config_t btn_1 ={};
    btn_1.mode=GPIO_MODE_INPUT;
    btn_1.intr_type=GPIO_INTR_NEGEDGE;
    btn_1.pin_bit_mask=(1ULL<<button_pin);
    btn_1.pull_up_en=GPIO_PULLUP_ENABLE;
    btn_1.pull_down_en=GPIO_PULLDOWN_DISABLE;
    gpio_config (&btn_1);


    gpio_config_t led_1={};
    led_1.intr_type=GPIO_INTR_DISABLE;
    led_1.mode=GPIO_MODE_OUTPUT;
    led_1.pull_up_en=GPIO_PULLUP_DISABLE;
    led_1.pull_down_en=GPIO_PULLDOWN_DISABLE;
    led_1.pin_bit_mask=(1ULL<<led_pin);
    gpio_config(&led_1);


//Installing ISR
    gpio_install_isr_service(0);
    gpio_isr_handler_add(button_pin,isr_handler,NULL);


    while (1)

    {
        vTaskDelay(pdMS_TO_TICKS(200));
    }
    



}