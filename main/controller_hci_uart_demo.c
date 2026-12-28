
/*
 * SPDX-FileCopyrightText: 2021 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */

#include <stdio.h>
#include <string.h>
#include "nvs_flash.h"
#include "esp_bt.h"
#include "soc/uhci_periph.h"
#include "driver/uart.h"
#include "esp_private/periph_ctrl.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_rom_sys.h"

void app_main(void)
{
    esp_err_t ret;

    esp_rom_printf("\n[DIAG] APP START\n");

    esp_rom_printf("[DIAG] NVS INIT START\n");

    ret = nvs_flash_init();

    esp_rom_printf("[DIAG] NVS INIT: 0x%x (%s)\n",
                   (unsigned int)ret, esp_err_to_name(ret));

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();

        esp_rom_printf("[DIAG] NVS RETRY: 0x%x (%s)\n",
                       (unsigned int)ret, esp_err_to_name(ret));
    }

    ESP_ERROR_CHECK(ret);

    esp_rom_printf("[DIAG] UHCI0 ENABLE START\n");

    periph_module_enable(PERIPH_UHCI0_MODULE);

    esp_rom_printf("[DIAG] UHCI0 ENABLE DONE\n");

    esp_bt_controller_config_t bt_cfg =
        BT_CONTROLLER_INIT_CONFIG_DEFAULT();

    bt_cfg.hci_uart_no = 0;

    esp_rom_printf("[DIAG] HCI UART: %d\n",
                   bt_cfg.hci_uart_no);

    esp_rom_printf("[DIAG] HCI BAUD: %u\n",
                   (unsigned int)bt_cfg.hci_uart_baudrate);

    esp_rom_printf("[DIAG] BT INIT START\n");

    ret = esp_bt_controller_init(&bt_cfg);

    esp_rom_printf("[DIAG] BT INIT: 0x%x (%s)\n",
                   (unsigned int)ret, esp_err_to_name(ret));

    if (ret != ESP_OK) {
        return;
    }

    esp_rom_printf("[DIAG] BT STATUS: %d\n",
                   esp_bt_controller_get_status());

    esp_rom_printf("[DIAG] BT ENABLE START\n");

    ret = esp_bt_controller_enable(ESP_BT_MODE_BTDM);

    esp_rom_printf("[DIAG] BT ENABLE: 0x%x (%s)\n",
                   (unsigned int)ret, esp_err_to_name(ret));

    if (ret != ESP_OK) {
        return;
    }

    esp_rom_printf("[DIAG] BT STATUS: %d\n",
                   esp_bt_controller_get_status());

    esp_rom_printf("[DIAG] APP COMPLETE\n");
}
