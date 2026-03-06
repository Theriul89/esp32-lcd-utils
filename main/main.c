#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/spi_master.h"
#include "driver/gpio.h"

#include "esp_err.h"
#include "esp_log.h"

#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_panel_ops.h"

#include <screenController.h>
#include <layer.h>
#include <sparkleVFX.h>

// Pinout
#define PIN_CS 15
#define PIN_DC 25
#define PIN_RST 26
#define PIN_MOSI_SDA 13
#define PIN_SCLK 14

// Screen properties
// (128 x 160 px ST7735, in this example xy_swap is set to true, so we swap its dimensions)
#define SCREEN_WIDTH 160
#define SCREEN_HEIGHT 128

// Example colours RGB565 (red, green and blue are little-endian, must be swapped)
#define HEX_RED 0xF800
#define HEX_GREEN 0x07E0
#define HEX_BLUE 0x001F
#define HEX_BACKGROUND 0x1084 // Half grey (big-endian for convenience)

// When reading EMBED_FILES binary data, it is read in big-endian, so we needn't a conversion process for these
// extern const uint16_t test_start[] asm("_binary_test_area_start");
// extern const uint16_t test_end[] asm("_binary_test_area_end");

// Vivid/Stasis logo (go play it, it's free on Steam) 119 x 40 px
extern uint16_t vs_start[] asm("_binary_vs_logo_start");
extern uint16_t vs_end[] asm("_binary_vs_logo_end");

// Allison sprite (SPOILER) 128 x 160 px
extern uint16_t alli_start[] asm("_binary_alli_bin_start");
extern uint16_t alli_end[] asm("_binary_alli_bin_end");

void app_main(void)
{
    // Setup SPI bus
    spi_bus_config_t buscfg = {
        .sclk_io_num = PIN_SCLK,
        .mosi_io_num = PIN_MOSI_SDA,
        .miso_io_num = -1, // -1 == undefined
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = sizeof(uint16_t) * SCREEN_WIDTH * SCREEN_HEIGHT, // 2 B * screen_size
    };

    ESP_ERROR_CHECK(spi_bus_initialize(SPI3_HOST, &buscfg, SPI_DMA_CH_AUTO));

    esp_lcd_panel_io_handle_t io_handle = NULL;

    esp_lcd_panel_io_spi_config_t io_config = {
        .dc_gpio_num = PIN_DC,
        .cs_gpio_num = PIN_CS,
        .pclk_hz = 40 * 1000 * 1000,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
        .spi_mode = 0,
        .trans_queue_depth = 1,
    };

    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi(
        SPI3_HOST, &io_config, &io_handle));

    esp_lcd_panel_handle_t *panel_handle = malloc(sizeof(esp_lcd_panel_handle_t));

    esp_lcd_panel_dev_config_t panel_config = {
        .reset_gpio_num = PIN_RST,
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
        .bits_per_pixel = 16, // RGB565 is 2 B long
    };

    // Cant swap data endianness via driver (using ST7735)
    ESP_ERROR_CHECK(esp_lcd_new_panel_st7789(
        io_handle, &panel_config, panel_handle));

    // Init and enable screen updates
    ESP_ERROR_CHECK(esp_lcd_panel_reset(*panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_init(*panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(*panel_handle, true));

    // Rotations (optional, if swap_xy is used then swap SCREEN_WIDTH and SCREEN_HEIGHT too)
    ESP_ERROR_CHECK(esp_lcd_panel_swap_xy(*panel_handle, true));
    ESP_ERROR_CHECK(esp_lcd_panel_mirror(*panel_handle, true, false)); // 90º anticlockwise

    // Set origin (upper-left corner)
    ESP_ERROR_CHECK(esp_lcd_panel_set_gap(*panel_handle, 0, 0));

    screenController_t *sc = malloc(sizeof(screenController_t));
    screenController_init(sc, panel_handle, SCREEN_WIDTH, SCREEN_HEIGHT, 3, HEX_BACKGROUND);

    // Preeemptive framebuffer init for testing purposes
    // for (int i = 0; i < SCREEN_HEIGHT; i++)
    // {
    //     for (int j = 0; j < SCREEN_WIDTH; j++)
    //     {
    //         switch (j % 3)
    //         {
    //         case 0:
    //             sc->fb->data[i * SCREEN_WIDTH + j] = HEX_RED;
    //             break;
    //         case 1:
    //             sc->fb->data[i * SCREEN_WIDTH + j] = HEX_GREEN;
    //             break;
    //         case 2:
    //             sc->fb->data[i * SCREEN_WIDTH + j] = HEX_BLUE;
    //             break;
    //         default:
    //             sc->fb->data[i * SCREEN_WIDTH + j] = 0xFFFF;
    //             break;
    //         }
    //     }
    // }

    // vfx_t + layer_t usage
    vfx_t *vfx_logo = malloc(sizeof(vfx_t));
    vfx_init_alpha(vfx_logo, 5, 0, 119, 40, vs_start, vs_start[0]);
    layer_t *layer_logo = malloc(sizeof(layer_t));
    layer_init(layer_logo, 1);
    layer_logo->vfxs[0] = vfx_logo;

    vfx_t *vfx_alli = malloc(sizeof(vfx_t));
    vfx_init_alpha(vfx_alli, 0, 0, 128, 160, alli_start, alli_start[0]);
    layer_t *layer_alli = malloc(sizeof(layer_t));
    layer_init(layer_alli, 1);
    layer_alli->vfxs[0] = vfx_alli;

    // Layer controller
    vfx_sparkle_layer_t *layer_sparkles = malloc(sizeof(vfx_sparkle_layer_t));
    vfx_sparkle_init(layer_sparkles, 128, 160);

    // Set layers in screenController
    sc->layers[0] = layer_alli;
    sc->layers[1] = layer_sparkles->layerData; // layerData is of type layer_t*
    sc->layers[2] = layer_logo;

    while (true)
    {
        screenController_draw(sc);
        vfx_sparkle_update(layer_sparkles);
        vTaskDelay(pdMS_TO_TICKS(1000 / 24)); // 1000ms / 24 FPS = 41 ms/frame
    }
}