// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_storage.h"

#include <dirent.h>
#include <stdio.h>

#include "driver/sdspi_host.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_vfs_fat.h"
#include "hal_spi_bus.h"
#include "ismus_board.h"
#include "sdmmc_cmd.h"

#define BUS_TIMEOUT pdMS_TO_TICKS(1000)

static const char *TAG = "hal_storage";

static sdmmc_card_t *s_card;

esp_err_t hal_storage_init(void)
{
    const ismus_board_t *board = ismus_board_get();

    sdmmc_host_t host = SDSPI_HOST_DEFAULT();
    host.slot = board->spi.host;

    sdspi_device_config_t slot = SDSPI_DEVICE_CONFIG_DEFAULT();
    slot.host_id = board->spi.host;
    slot.gpio_cs = board->spi.sd_cs_gpio;

    esp_vfs_fat_sdmmc_mount_config_t mount_cfg = {
        .format_if_mount_failed = false,
        .max_files = 5,
        .allocation_unit_size = 16 * 1024,
    };

    ESP_RETURN_ON_ERROR(hal_spi_bus_acquire(ISMUS_SPI_DEV_SD, BUS_TIMEOUT), TAG, "bus");
    esp_err_t err = esp_vfs_fat_sdspi_mount(HAL_STORAGE_ROOT, &host, &slot, &mount_cfg, &s_card);
    hal_spi_bus_release();

    if (err != ESP_OK) {
        ESP_LOGW(TAG, "no SD card mounted (%s)", esp_err_to_name(err));
        s_card = NULL;
        return err;
    }
    ESP_LOGI(TAG, "SD card mounted at %s", HAL_STORAGE_ROOT);
    return ESP_OK;
}

bool hal_storage_mounted(void)
{
    return s_card != NULL;
}

esp_err_t hal_storage_list(const char *path, hal_storage_entry_cb_t cb, void *ctx)
{
    ESP_RETURN_ON_FALSE(s_card, ESP_ERR_INVALID_STATE, TAG, "not mounted");
    ESP_RETURN_ON_FALSE(path && cb, ESP_ERR_INVALID_ARG, TAG, "invalid args");

    char full[128];
    int len = snprintf(full, sizeof(full), "%s/%s", HAL_STORAGE_ROOT, path[0] == '/' ? path + 1 : path);
    ESP_RETURN_ON_FALSE(len > 0 && len < (int)sizeof(full), ESP_ERR_INVALID_SIZE, TAG, "path");

    ESP_RETURN_ON_ERROR(hal_spi_bus_acquire(ISMUS_SPI_DEV_SD, BUS_TIMEOUT), TAG, "bus");
    esp_err_t err = ESP_OK;
    DIR *dir = opendir(full);
    if (!dir) {
        err = ESP_ERR_NOT_FOUND;
    } else {
        struct dirent *entry;
        while ((entry = readdir(dir)) != NULL) {
            if (!cb(entry->d_name, entry->d_type == DT_DIR, ctx)) {
                break;
            }
        }
        closedir(dir);
    }
    hal_spi_bus_release();
    return err;
}
