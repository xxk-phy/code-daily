#include "clock.h"
#include "delay.h"

#define RTC_MAGIC       0x5A5A
#define RTC_MAGIC_REG   BKP_DR2

/* Howard Hinnant 的日期算法，以 1970-01-01 为原点 */
static int32_t days_from_civil(int32_t y, int32_t m, int32_t d)
{
    int32_t era;
    int32_t yoe, doy, doe;

    y -= (m <= 2);
    era = (y >= 0 ? y : y - 399) / 400;
    yoe = y - era * 400;
    doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;

    return era * 146097 + doe - 719468;
}

static void civil_from_days(int32_t z, int32_t *y, int32_t *m, int32_t *d)
{
    int32_t era;
    int32_t doe, yoe, doy, mp;

    z += 719468;
    era = (z >= 0 ? z : z - 146096) / 146097;
    doe = z - era * 146097;
    yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    *y = yoe + era * 400;
    doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    mp = (5 * doy + 2) / 153;
    *d = doy - (153 * mp + 2) / 5 + 1;
    *m = mp + (mp < 10 ? 3 : -9);
    *y += (*m <= 2);
}

static uint32_t epoch_from_datetime(int32_t y, uint32_t mo, uint32_t d,
                                    uint32_t h, uint32_t mi, uint32_t s)
{
    return (uint32_t)(days_from_civil(y, mo, d) * 86400 +
                      (int32_t)(h * 3600 + mi * 60 + s));
}

static void rtc_hw_config(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR | RCC_APB1Periph_BKP, ENABLE);
    PWR_BackupAccessCmd(ENABLE);

    RCC_LSEConfig(RCC_LSE_ON);
    {
        uint32_t timeout = 5000;
        while (RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET && timeout) {
            delay_ms(1);
            timeout--;
        }
    }

    if (RCC_GetFlagStatus(RCC_FLAG_LSERDY) != RESET) {
        RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
    } else {
        /* LSE 起振失败，退化为 LSI */
        RCC_LSICmd(ENABLE);
        while (RCC_GetFlagStatus(RCC_FLAG_LSIRDY) == RESET) {
        }
        RCC_RTCCLKConfig(RCC_RTCCLKSource_LSI);
    }

    RCC_RTCCLKCmd(ENABLE);
    RTC_WaitForSynchro();
    RTC_WaitForLastTask();

    if (RCC_GetFlagStatus(RCC_FLAG_LSERDY) != RESET) {
        RTC_SetPrescaler(32767);          /* 32.768kHz -> 1Hz */
    } else {
        RTC_SetPrescaler(39999);          /* LSI 约 40kHz */
    }
    RTC_WaitForLastTask();
}

void clock_init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR | RCC_APB1Periph_BKP, ENABLE);
    PWR_BackupAccessCmd(ENABLE);

    if (BKP_ReadBackupRegister(RTC_MAGIC_REG) != RTC_MAGIC) {
        rtc_hw_config();

        /* 首次上电：默认 2026-12-09 00:00:00 */
        RTC_SetCounter(epoch_from_datetime(2026, 12, 9, 0, 0, 0));
        RTC_WaitForLastTask();

        BKP_WriteBackupRegister(RTC_MAGIC_REG, RTC_MAGIC);
        RCC_ClearFlag();
    } else {
        RTC_WaitForSynchro();
        RTC_WaitForLastTask();
    }

    PWR_BackupAccessCmd(DISABLE);
}

uint32_t clock_epoch(void)
{
    return RTC_GetCounter();
}

void clock_set_epoch(uint32_t epoch)
{
    PWR_BackupAccessCmd(ENABLE);
    RTC_SetCounter(epoch);
    RTC_WaitForLastTask();
    BKP_WriteBackupRegister(RTC_MAGIC_REG, RTC_MAGIC);
    PWR_BackupAccessCmd(DISABLE);
}

void clock_get(DateTime *dt)
{
    uint32_t epoch = RTC_GetCounter();
    int32_t days = (int32_t)(epoch / 86400);
    uint32_t secs = epoch % 86400;
    int32_t y;
    int32_t m, d;

    civil_from_days(days, &y, &m, &d);

    dt->year = (uint16_t)y;
    dt->month = (uint8_t)m;
    dt->day = (uint8_t)d;
    dt->hour = (uint8_t)(secs / 3600);
    dt->minute = (uint8_t)((secs % 3600) / 60);
    dt->second = (uint8_t)(secs % 60);
    dt->weekday = (uint8_t)((days + 4 + 7) % 7);   /* 1970-01-01 是周四 */
}
