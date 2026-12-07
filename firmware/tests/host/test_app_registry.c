// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "app_registry.h"
#include "unity.h"

static void noop_start(void *parent)
{
    (void)parent;
}

static const ekoos_app_t app_about = {
    .id = "about", .name = "About", .required_hw = ISMUS_HW_DISPLAY, .start = noop_start};
static const ekoos_app_t app_files = {
    .id = "files", .name = "Files", .required_hw = ISMUS_HW_SD, .start = noop_start};
static const ekoos_app_t app_subghz_dual = {
    .id = "subghz_dual",
    .name = "Sub-GHz dual",
    .required_hw = ISMUS_HW_SUBGHZ_433 | ISMUS_HW_SUBGHZ_868,
    .start = noop_start};
static const ekoos_app_t app_broken = {
    .id = "broken", .name = "Broken", .required_hw = 0, .start = NULL};

static const ekoos_app_t *const all_apps[] = {
    &app_about, &app_files, &app_subghz_dual, &app_broken};
#define ALL_COUNT (sizeof(all_apps) / sizeof(all_apps[0]))

void setUp(void) {}
void tearDown(void) {}

static void test_no_requirements_beyond_display(void)
{
    TEST_ASSERT_TRUE(ekoos_app_available(&app_about, ISMUS_HW_DISPLAY));
    TEST_ASSERT_FALSE(ekoos_app_available(&app_about, 0));
}

static void test_all_required_bits_needed(void)
{
    TEST_ASSERT_FALSE(ekoos_app_available(&app_subghz_dual, ISMUS_HW_SUBGHZ_433));
    TEST_ASSERT_TRUE(
        ekoos_app_available(&app_subghz_dual, ISMUS_HW_SUBGHZ_433 | ISMUS_HW_SUBGHZ_868));
}

static void test_app_without_start_is_hidden(void)
{
    TEST_ASSERT_FALSE(ekoos_app_available(&app_broken, 0xFFFFFFFFu));
    TEST_ASSERT_FALSE(ekoos_app_available(NULL, 0xFFFFFFFFu));
}

static void test_filter_keeps_order(void)
{
    const ekoos_app_t *out[ALL_COUNT];
    size_t n = ekoos_app_filter(all_apps, ALL_COUNT, 0xFFFFFFFFu, out, ALL_COUNT);
    TEST_ASSERT_EQUAL_size_t(3, n);
    TEST_ASSERT_EQUAL_PTR(&app_about, out[0]);
    TEST_ASSERT_EQUAL_PTR(&app_files, out[1]);
    TEST_ASSERT_EQUAL_PTR(&app_subghz_dual, out[2]);
}

static void test_filter_one_without_sd(void)
{
    const ekoos_app_t *out[ALL_COUNT];
    size_t n = ekoos_app_filter(all_apps, ALL_COUNT, ISMUS_HW_DISPLAY | ISMUS_HW_SUBGHZ_433, out,
                                ALL_COUNT);
    TEST_ASSERT_EQUAL_size_t(1, n);
    TEST_ASSERT_EQUAL_PTR(&app_about, out[0]);
}

static void test_filter_respects_capacity(void)
{
    const ekoos_app_t *out[1];
    size_t n = ekoos_app_filter(all_apps, ALL_COUNT, 0xFFFFFFFFu, out, 1);
    TEST_ASSERT_EQUAL_size_t(1, n);
    TEST_ASSERT_EQUAL_PTR(&app_about, out[0]);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_no_requirements_beyond_display);
    RUN_TEST(test_all_required_bits_needed);
    RUN_TEST(test_app_without_start_is_hidden);
    RUN_TEST(test_filter_keeps_order);
    RUN_TEST(test_filter_one_without_sd);
    RUN_TEST(test_filter_respects_capacity);
    return UNITY_END();
}
