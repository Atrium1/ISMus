// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include <string.h>

#include "eko_fsm.h"
#include "unity.h"

static eko_fsm_t fsm;

void setUp(void)
{
    eko_fsm_init(&fsm);
}

void tearDown(void) {}

static void test_starts_idle(void)
{
    TEST_ASSERT_EQUAL(EKO_STATE_IDLE, eko_fsm_state(&fsm));
}

static void test_rx_start_stop(void)
{
    eko_fsm_handle(&fsm, EKO_INPUT_RX_START, 0);
    TEST_ASSERT_EQUAL(EKO_STATE_RX, eko_fsm_state(&fsm));
    eko_fsm_handle(&fsm, EKO_INPUT_RX_STOP, 0);
    TEST_ASSERT_EQUAL(EKO_STATE_IDLE, eko_fsm_state(&fsm));
}

static void test_tx_beats_rx(void)
{
    eko_fsm_handle(&fsm, EKO_INPUT_RX_START, 0);
    eko_fsm_handle(&fsm, EKO_INPUT_TX_START, 0);
    TEST_ASSERT_EQUAL(EKO_STATE_TX, eko_fsm_state(&fsm));
    eko_fsm_handle(&fsm, EKO_INPUT_TX_STOP, 0);
    TEST_ASSERT_EQUAL(EKO_STATE_RX, eko_fsm_state(&fsm));
}

static void test_success_expires(void)
{
    eko_fsm_handle(&fsm, EKO_INPUT_SUCCESS, 1000);
    eko_fsm_tick(&fsm, 1000 + EKO_SUCCESS_DURATION_MS - 1);
    TEST_ASSERT_EQUAL(EKO_STATE_SUCCESS, eko_fsm_state(&fsm));
    eko_fsm_tick(&fsm, 1000 + EKO_SUCCESS_DURATION_MS);
    TEST_ASSERT_EQUAL(EKO_STATE_IDLE, eko_fsm_state(&fsm));
}

static void test_success_expires_across_wraparound(void)
{
    uint32_t start = UINT32_MAX - 100;
    eko_fsm_handle(&fsm, EKO_INPUT_SUCCESS, start);
    eko_fsm_tick(&fsm, start + 50);
    TEST_ASSERT_EQUAL(EKO_STATE_SUCCESS, eko_fsm_state(&fsm));
    eko_fsm_tick(&fsm, start + EKO_SUCCESS_DURATION_MS + 10);
    TEST_ASSERT_EQUAL(EKO_STATE_IDLE, eko_fsm_state(&fsm));
}

static void test_low_battery_below_success_above_gps(void)
{
    eko_fsm_handle(&fsm, EKO_INPUT_GPS_ON, 0);
    TEST_ASSERT_EQUAL(EKO_STATE_GPS, eko_fsm_state(&fsm));
    eko_fsm_handle(&fsm, EKO_INPUT_BATTERY_LOW, 0);
    TEST_ASSERT_EQUAL(EKO_STATE_LOW_BATTERY, eko_fsm_state(&fsm));
    eko_fsm_handle(&fsm, EKO_INPUT_SUCCESS, 0);
    TEST_ASSERT_EQUAL(EKO_STATE_SUCCESS, eko_fsm_state(&fsm));
    eko_fsm_tick(&fsm, EKO_SUCCESS_DURATION_MS);
    TEST_ASSERT_EQUAL(EKO_STATE_LOW_BATTERY, eko_fsm_state(&fsm));
    eko_fsm_handle(&fsm, EKO_INPUT_BATTERY_OK, 0);
    TEST_ASSERT_EQUAL(EKO_STATE_GPS, eko_fsm_state(&fsm));
    eko_fsm_handle(&fsm, EKO_INPUT_GPS_OFF, 0);
    TEST_ASSERT_EQUAL(EKO_STATE_IDLE, eko_fsm_state(&fsm));
}

static void test_state_names(void)
{
    TEST_ASSERT_EQUAL_STRING("idle", eko_state_name(EKO_STATE_IDLE));
    TEST_ASSERT_EQUAL_STRING("gps", eko_state_name(EKO_STATE_GPS));
    TEST_ASSERT_EQUAL_STRING("unknown", eko_state_name(EKO_STATE_COUNT));
    for (int s = 0; s < EKO_STATE_COUNT; s++) {
        TEST_ASSERT_NOT_NULL(eko_state_name((eko_state_t)s));
        TEST_ASSERT_TRUE(strlen(eko_state_name((eko_state_t)s)) > 0);
    }
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_starts_idle);
    RUN_TEST(test_rx_start_stop);
    RUN_TEST(test_tx_beats_rx);
    RUN_TEST(test_success_expires);
    RUN_TEST(test_success_expires_across_wraparound);
    RUN_TEST(test_low_battery_below_success_above_gps);
    RUN_TEST(test_state_names);
    return UNITY_END();
}
