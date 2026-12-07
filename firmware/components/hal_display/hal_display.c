// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_display.h"

#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_log.h"
#include "esp_lvgl_port.h"
#include "ismus_board.h"

#define LVGL_BUFFER_LINES 40

static const char *TAG = "hal_display";

static lv_display_t *s_display;
static gpio_num_t s_backlight = GPIO_NUM_NC;

static esp_err_t output_pins_init(const ismus_board_t *board)
{
    gpio_config_t cfg = {
        .pin_bit_mask = (1ULL << board->lcd.power_on) | (1ULL << board->lcd.rd) |
                        (1ULL << board->lcd.backlight),
        .mode = GPIO_MODE_OUTPUT,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&cfg), TAG, "gpio");
    gpio_set_level(board->lcd.power_on, 1);
    // RD is unused but must idle high on the i80 bus.
    gpio_set_level(board->lcd.rd, 1);
    gpio_set_level(board->lcd.backlight, 0);
    return ESP_OK;
}

esp_err_t hal_display_init(void)
{
    const ismus_board_t *board = ismus_board_get();
    s_backlight = board->lcd.backlight;

    ESP_RETURN_ON_ERROR(output_pins_init(board), TAG, "pins");

    esp_lcd_i80_bus_handle_t bus = NULL;
    esp_lcd_i80_bus_config_t bus_cfg = {
        .clk_src = LCD_CLK_SRC_DEFAULT,
        .dc_gpio_num = board->lcd.dc,
        .wr_gpio_num = board->lcd.wr,
        .bus_width = 8,
        .max_transfer_bytes = board->lcd.h_res * LVGL_BUFFER_LINES * sizeof(uint16_t),
    };
    for (int i = 0; i < 8; i++) {
        bus_cfg.data_gpio_nums[i] = board->lcd.data[i];
    }
    ESP_RETURN_ON_ERROR(esp_lcd_new_i80_bus(&bus_cfg, &bus), TAG, "i80 bus");

    esp_lcd_panel_io_handle_t io = NULL;
    esp_lcd_panel_io_i80_config_t io_cfg = {
        .cs_gpio_num = board->lcd.cs,
        .pclk_hz = board->lcd.pclk_hz,
        .trans_queue_depth = 10,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
        .dc_levels =
            {
                .dc_idle_level = 0,
                .dc_cmd_level = 0,
                .dc_dummy_level = 0,
                .dc_data_level = 1,
            },
        .flags.swap_color_bytes = 1,
    };
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_io_i80(bus, &io_cfg, &io), TAG, "panel io");

    esp_lcd_panel_handle_t panel = NULL;
    esp_lcd_panel_dev_config_t panel_cfg = {
        .reset_gpio_num = board->lcd.rst,
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
        .bits_per_pixel = 16,
    };
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_st7789(io, &panel_cfg, &panel), TAG, "st7789");

    // Landscape orientation and the 35 px row offset of the 170 px panel,
    // as in LilyGO's T-Display S3 factory example.
    ESP_RETURN_ON_ERROR(esp_lcd_panel_reset(panel), TAG, "reset");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_init(panel), TAG, "init");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_invert_color(panel, true), TAG, "invert");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_swap_xy(panel, true), TAG, "swap");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_mirror(panel, false, true), TAG, "mirror");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_set_gap(panel, board->lcd.gap_x, board->lcd.gap_y), TAG,
                        "gap");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_disp_on_off(panel, true), TAG, "on");

    const lvgl_port_cfg_t port_cfg = ESP_LVGL_PORT_INIT_CONFIG();
    ESP_RETURN_ON_ERROR(lvgl_port_init(&port_cfg), TAG, "lvgl port");

    const lvgl_port_display_cfg_t disp_cfg = {
        .io_handle = io,
        .panel_handle = panel,
        .buffer_size = board->lcd.h_res * LVGL_BUFFER_LINES,
        .double_buffer = true,
        .hres = board->lcd.h_res,
        .vres = board->lcd.v_res,
        .monochrome = false,
        .flags =
            {
                .buff_dma = true,
            },
    };
    s_display = lvgl_port_add_disp(&disp_cfg);
    ESP_RETURN_ON_FALSE(s_display, ESP_FAIL, TAG, "lvgl display");

    hal_display_set_backlight(true);
    ESP_LOGI(TAG, "display %ux%u ready", board->lcd.h_res, board->lcd.v_res);
    return ESP_OK;
}

lv_display_t *hal_display_get(void)
{
    return s_display;
}

bool hal_display_lock(uint32_t timeout_ms)
{
    return lvgl_port_lock(timeout_ms);
}

void hal_display_unlock(void)
{
    lvgl_port_unlock();
}

void hal_display_set_backlight(bool on)
{
    if (s_backlight != GPIO_NUM_NC) {
        gpio_set_level(s_backlight, on ? 1 : 0);
    }
}
