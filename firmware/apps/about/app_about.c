// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "app_about.h"

#include "esp_app_desc.h"
#include "ismus_board.h"
#include "lvgl.h"
#include "ui_shell.h"

static const struct {
    ismus_hw_t bit;
    const char *name;
} s_hw_names[] = {
    {ISMUS_HW_SD, "microSD"},
    {ISMUS_HW_EXPANDER, "MCP23017"},
    {ISMUS_HW_SUBGHZ_433, "CC1101 433"},
    {ISMUS_HW_SUBGHZ_868, "CC1101 868"},
    {ISMUS_HW_NFC, "PN532"},
    {ISMUS_HW_RFID125, "RFID 125k"},
    {ISMUS_HW_IR, "IR"},
    {ISMUS_HW_NRF24, "NRF24 #1"},
    {ISMUS_HW_NRF24_2, "NRF24 #2"},
    {ISMUS_HW_LORA, "LoRa"},
    {ISMUS_HW_GPS, "GPS"},
    {ISMUS_HW_FUEL_GAUGE, "MAX17048"},
};

static void add_line(lv_obj_t *list, const char *text)
{
    lv_obj_t *label = lv_list_add_text(list, text);
    lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);
}

static void about_start(void *parent)
{
    const ismus_board_t *board = ismus_board_get();
    const esp_app_desc_t *app = esp_app_get_description();
    ismus_hw_mask_t present = ui_shell_present_hw();

    lv_obj_t *list = lv_list_create(parent);
    lv_obj_set_size(list, LV_PCT(100), LV_PCT(100));

    char line[64];
    lv_snprintf(line, sizeof(line), "%s - EkoOS %s", board->name, app->version);
    add_line(list, line);
    add_line(list, "GPL-3.0-or-later - github.com/Atrium1/ISMus-One");

    for (size_t i = 0; i < sizeof(s_hw_names) / sizeof(s_hw_names[0]); i++) {
        if (!(board->wired_hw & s_hw_names[i].bit)) {
            continue;
        }
        bool found = (present & s_hw_names[i].bit) != 0;
        lv_obj_t *button = lv_list_add_button(list, found ? LV_SYMBOL_OK : LV_SYMBOL_CLOSE,
                                              s_hw_names[i].name);
        lv_obj_set_style_text_color(button, found ? ui_shell_accent() : lv_palette_main(LV_PALETTE_GREY),
                                    0);
    }
}

const ekoos_app_t app_about = {
    .id = "about",
    .name = "About",
    .icon = LV_SYMBOL_LIST,
    .required_hw = ISMUS_HW_DISPLAY,
    .start = about_start,
};
