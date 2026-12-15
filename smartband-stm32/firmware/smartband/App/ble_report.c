#include "ble_report.h"
#include "hc05.h"
#include "clock.h"
#include "pedometer.h"
#include "heart_rate.h"
#include "battery.h"
#include "ui.h"
#include "delay.h"

static uint32_t s_last_report_ms = 0;

void ble_init(void)
{
    hc05_init();
    hc05_send("{\"type\":\"hello\",\"fw\":\"" FW_VERSION "\"}\r\n");
    s_last_report_ms = millis();
}

static void ble_handle_command(const char *line)
{
    if (strncmp(line, "TIME=", 5) == 0) {
        uint32_t epoch = 0;
        const char *p = line + 5;

        while (*p >= '0' && *p <= '9') {
            epoch = epoch * 10U + (uint32_t)(*p - '0');
            p++;
        }
        if (epoch > 1600000000U) {
            clock_set_epoch(epoch);
            hc05_send("{\"ack\":\"time\"}\r\n");
        }
    } else if (strcmp(line, "RESET") == 0) {
        pedometer_reset();
        hc05_send("{\"ack\":\"reset\"}\r\n");
    } else if (strncmp(line, "PAGE=", 5) == 0) {
        ui_request_page((uint8_t)(line[5] - '0'));
        hc05_send("{\"ack\":\"page\"}\r\n");
    } else if (strcmp(line, "PING") == 0) {
        hc05_send("{\"ack\":\"pong\"}\r\n");
    } else if (strncmp(line, "LED=", 4) == 0) {
        /* 预留：远程控制，当前忽略 */
        hc05_send("{\"ack\":\"led\"}\r\n");
    }
}

static void ble_report(void)
{
    DateTime dt;
    char buf[160];

    clock_get(&dt);
    snprintf(buf, sizeof(buf),
             "{\"t\":\"%04u-%02u-%02u %02u:%02u:%02u\",\"steps\":%lu,\"dist\":%lu,"
             "\"kcal\":%u,\"hr\":%u,\"spo2\":%u,\"bat\":%u}\r\n",
             dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second,
             (unsigned long)pedometer_steps(),
             (unsigned long)pedometer_distance_m(),
             pedometer_calories(),
             hr_bpm(), hr_spo2(), battery_percent());
    hc05_send(buf);
}

void ble_task(void)
{
    char line[96];

    while (hc05_read_line(line, sizeof(line))) {
        if (line[0] != '\0') {
            ble_handle_command(line);
        }
    }

    if (millis() - s_last_report_ms >= 1000U) {
        s_last_report_ms = millis();
        ble_report();
    }
}
