// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "app_files.h"

#include "hal_storage.h"
#include "lvgl.h"

#define MAX_ENTRIES 64

typedef struct {
    lv_obj_t *list;
    int count;
} list_ctx_t;

static bool add_entry(const char *name, bool is_dir, void *arg)
{
    list_ctx_t *ctx = arg;
    lv_list_add_button(ctx->list, is_dir ? LV_SYMBOL_DIRECTORY : LV_SYMBOL_FILE, name);
    return ++ctx->count < MAX_ENTRIES;
}

static void files_start(void *parent)
{
    lv_obj_t *list = lv_list_create(parent);
    lv_obj_set_size(list, LV_PCT(100), LV_PCT(100));

    list_ctx_t ctx = {.list = list};
    if (hal_storage_list("/", add_entry, &ctx) != ESP_OK) {
        lv_list_add_text(list, "Cannot read the SD card");
    } else if (ctx.count == 0) {
        lv_list_add_text(list, "SD card is empty");
    }
}

const ekoos_app_t app_files = {
    .id = "files",
    .name = "Files",
    .icon = LV_SYMBOL_SD_CARD,
    .required_hw = ISMUS_HW_SD,
    .start = files_start,
};
