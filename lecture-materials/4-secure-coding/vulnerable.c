/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_mac.h"

volatile char adminMode = 0;

void setAdminMode() {
    adminMode = 1;
}

void vulnerableMQTTHandler(const char *message) {
    char smallbuffer[48];
    // Vulnerability: no bounds check! If message is longer than buffer, stack memory (including return address) can be overwritten.
    strcpy(smallbuffer, message);
    
    // In a normal flow, processing continues here.
    printf("Processed MQTT Message: %s\n", smallbuffer);
    if (strcmp(smallbuffer, "admin") == 0) {
        setAdminMode();
    }
    fflush(stdout);
}

// the attack is to modify this buffer content!
char buffer[80] = "MQTT message";


void app_main(void)
{
    printf("Hello world!\n");
    for (;;) {
        vulnerableMQTTHandler(buffer);
        if(adminMode) {
            printf("ADMIN MODE!!!\n");
        }
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

