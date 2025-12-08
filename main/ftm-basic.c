
#include "argtable3/argtable3.h"
#include "cmd_system.h"
#include "esp_console.h"
#include "esp_err.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_mac.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "nvs_flash.h"
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

void app_main(void) {
  esp_err_t ret = nvs_flash_init();
  if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
      ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    ESP_ERROR_CHECK(nvs_flash_erase());
    ret = nvs_flash_init();
  }
  ESP_ERROR_CHECK(ret);

  initialise_wifi();

  esp_console_repl_t *repl = NULL;
  esp_console_repl_config_t repl_config = ESP_CONSOLE_REPL_CONFIG_DEFAULT();

  repl_config.prompt = "ftm>";

#if defined(CONFIG_ESP_CONSOLE_UART_DEFAULT) ||                                \
    defined(CONFIG_ESP_CONSOLE_UART_CUSTOM)
  esp_console_dev_uart_config_t uart_config =
      ESP_CONSOLE_DEV_UART_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(esp_console_new_repl_uart(&uart_config, &repl_config, &repl));

#elif defined(CONFIG_ESP_CONSOLE_USB_CDC)
  esp_console_dev_usb_cdc_config_t hw_config =
      ESP_CONSOLE_DEV_CDC_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(
      esp_console_new_repl_usb_cdc(&hw_config, &repl_config, &repl));

#elif defined(CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG)
  esp_console_dev_usb_serial_jtag_config_t hw_config =
      ESP_CONSOLE_DEV_USB_SERIAL_JTAG_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(
      esp_console_new_repl_usb_serial_jtag(&hw_config, &repl_config, &repl));
#else
#error Unsupported console type
#endif

  /* Register commands */
  register_system();
  register_wifi();

  printf(
      "\n ===============================================================\n");
  printf(" |                  Steps to test FTM Initiator                 |\n");
  printf(" |                                                              |\n");
  printf(" |  1. Use 'scan' command to scan AP's. In results, check AP's  |\n");
  printf(" |     with tag '[FTM Responder]' for supported AP's            |\n");
  printf(" |  2. Optionally connect to the AP with 'sta <SSID> <password>'|\n");
  printf(" |  3. Initiate FTM with 'ftm -I -s <SSID>'                     |\n");
  printf(" |______________________________________________________________|\n");
  printf(" |                  Steps to test FTM Responder                 |\n");
  printf(" |                                                              |\n");
  printf(" |  1. Start SoftAP with command 'ap <SSID> <password>'         |\n");
  printf(" |  2. Optionally add '-c <ch>' to set channel, '-b 40' for 40M |\n");
  printf(" |  3. Use 'help' for detailed information for all parameters   |\n");
  printf(
      " ================================================================\n\n");

  // start console REPL
  ESP_ERROR_CHECK(esp_console_start_repl(repl));
}
