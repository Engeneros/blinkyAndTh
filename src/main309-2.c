/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>



/* 1000 msec = 1 sec */
#define SLEEP_TIME_MS   1000

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/console/console.h>

/* Размер стека для второго потока */
#define SECOND_THREAD_STACK_SIZE 512
/* Размер стека для 3-го и 4-го потока */
#define MB_THREAD_STACK_SIZE 512
#define ADC_THREAD_STACK_SIZE 512

/* Приоритет второго потока (0 - высший приоритет среди кооперативных) */
#define SECOND_THREAD_PRIORITY 3
#define ADC_THREAD_PRIORITY 7
#define MB_THREAD_PRIORITY 1

/* The devicetree node identifier for the "led0" alias. */
#define LED0_NODE DT_ALIAS(led0)
#define LED1_NODE DT_ALIAS(led1)

/*
 * A build error on this line means your board is unsupported.
 * See the sample documentation for information on how to fix this.
 */

static char commBuff[64]; 
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static const struct gpio_dt_spec led1 = GPIO_DT_SPEC_GET(LED1_NODE, gpios);


/* --- Функция второго потока --- */
void second_thread_entry(void *arg1, void *arg2, void *arg3)
{
    while (1) {
        printk("Second thread run...\n");
        /* Засыпаем на 1 секунду, позволяя выполняться другим потокам */
        k_sleep(K_SECONDS(1));
    }
}
void adc_thread_entry(void *arg1, void *arg2, void *arg3)
{
	int ret = gpio_pin_configure_dt(&led1, GPIO_OUTPUT_ACTIVE);
	if (ret < 0)
		return;
    while (1)
	{
		ret = gpio_pin_toggle_dt(&led1);
        printk("adc: Enter 16 symbols:\n");

		// Ждем, пока пользователь что-то введет
		for (int symbCnt = 0; symbCnt < 10; ++symbCnt) 
			commBuff[symbCnt] = console_getchar();
		printk("adc*******finish\n");
        /* Засыпаем на 1 секунду, позволяя выполняться другим потокам */
		k_msleep(333);
    }
}

void mb_thread_entry(void *arg1, void *arg2, void *arg3)
{
	int ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0)
		return;
    while (1)
	{
		ret = gpio_pin_toggle_dt(&led);
        printk("mb begin---\n");
		for (int i = 0; i < 10; ++i)
			printk("%c", commBuff[i]);
		printk("mb=====finish\n");		
        k_msleep(SLEEP_TIME_MS);
    }
}

/* --- Данные для второго потока --- */
K_THREAD_STACK_DEFINE(second_thread_stack, SECOND_THREAD_STACK_SIZE);
static struct k_thread second_thread_data;

K_THREAD_STACK_DEFINE(adc_thread_stack, ADC_THREAD_STACK_SIZE);
static struct k_thread adc_thread_data;

K_THREAD_STACK_DEFINE(mb_thread_stack, MB_THREAD_STACK_SIZE);
static struct k_thread mb_thread_data;


void main(void)
{
	
	int ret;
	bool led_state = true;
	bool led_state1 = false;

	if (!gpio_is_ready_dt(&led) ||  !gpio_is_ready_dt(&led1))
		return;
	console_init();
    printk("Гmain thread created!\n");

    /* Создаем второй поток */
    k_tid_t second_tid = k_thread_create(&second_thread_data,
                                          second_thread_stack,
                                          K_THREAD_STACK_SIZEOF(second_thread_stack),
                                          second_thread_entry,
                                          NULL, NULL, NULL,
                                          SECOND_THREAD_PRIORITY,
                                          0,
                                          K_NO_WAIT); // Старт немедленно

    if (second_tid)
        printk("Second thread created.\n");
	
    k_tid_t adc_tid = k_thread_create(&adc_thread_data,
                                          adc_thread_stack,
                                          K_THREAD_STACK_SIZEOF(adc_thread_stack),
										  adc_thread_entry,
                                          NULL, NULL, NULL,
                                          ADC_THREAD_PRIORITY,
                                          0,
                                          K_NO_WAIT); // Старт немедленно

    if (adc_tid)
        printk("adc thread created.\n");
	
	   k_tid_t mb_tid = k_thread_create(&mb_thread_data,
                                          mb_thread_stack,
                                          K_THREAD_STACK_SIZEOF(mb_thread_stack),
										  mb_thread_entry,
                                          NULL, NULL, NULL,
                                          MB_THREAD_PRIORITY,
                                          0,
                                          K_NO_WAIT); // Старт немедленно

    if (mb_tid)
        printk("adc thread created.\n");


    /* Работа главного потока */
	
	while (1)
	{

	//	if (ret < 0)
	//		return 0;
	//	led_state = !led_state;
	//	printf("LED state: %s\n", led_state ? "ON" : "OFF");
//		k_msleep(SLEEP_TIME_MS);
		
//		ret = gpio_pin_toggle_dt(&led1);
//		if (ret < 0)
//			return 0;
//		led_state1 = !led_state1;
//		printf("LED1 state: %s\n", led_state ? "ON" : "OFF");
//		k_msleep(SLEEP_TIME_MS);
		printk("main thread.\n");
        k_sleep(K_MSEC(500)); 
	}
}
