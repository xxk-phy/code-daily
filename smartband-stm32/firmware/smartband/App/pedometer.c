#include "pedometer.h"
#include "delay.h"

#include <math.h>

#define STEP_MAGIC      0xA5A5
#define STEP_MAGIC_REG  BKP_DR3
#define STEP_DATA_REG   BKP_DR1

#define STEP_THRESHOLD  0.20f   /* 动态加速度阈值，g */
#define STEP_ARM_LEVEL  (-0.05f)
#define STEP_MIN_MS     280U

static float    s_gravity = 1.0f;
static uint8_t  s_armed = 0;
static uint32_t s_last_step_ms = 0;
static uint32_t s_steps = 0;
static uint32_t s_samples = 0;

void pedometer_init(void)
{
    uint16_t saved;
    uint16_t magic;

    s_gravity = 1.0f;
    s_armed = 0;
    s_last_step_ms = 0;
    s_samples = 0;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR | RCC_APB1Periph_BKP, ENABLE);
    PWR_BackupAccessCmd(ENABLE);
    magic = BKP_ReadBackupRegister(STEP_MAGIC_REG);
    if (magic == STEP_MAGIC) {
        saved = BKP_ReadBackupRegister(STEP_DATA_REG);
        s_steps = saved;
    } else {
        s_steps = 0;
        BKP_WriteBackupRegister(STEP_MAGIC_REG, STEP_MAGIC);
        BKP_WriteBackupRegister(STEP_DATA_REG, 0);
    }
    PWR_BackupAccessCmd(DISABLE);
}

static void pedometer_save(void)
{
    if (s_steps > 0xFFFF) {
        return;
    }
    PWR_BackupAccessCmd(ENABLE);
    BKP_WriteBackupRegister(STEP_DATA_REG, (uint16_t)s_steps);
    BKP_WriteBackupRegister(STEP_MAGIC_REG, STEP_MAGIC);
    PWR_BackupAccessCmd(DISABLE);
}

void pedometer_update(const MPU6050_Data *d)
{
    float ax, ay, az, mag, dyn;
    uint32_t now;

    ax = (float)d->ax / 16384.0f;
    ay = (float)d->ay / 16384.0f;
    az = (float)d->az / 16384.0f;
    mag = sqrtf(ax * ax + ay * ay + az * az);

    if (s_samples < 10) {
        s_gravity = mag;
        s_samples++;
        return;
    }

    s_gravity = s_gravity * 0.9f + mag * 0.1f;
    dyn = mag - s_gravity;

    now = millis();

    if (dyn < STEP_ARM_LEVEL) {
        s_armed = 1;
    }

    if (dyn > STEP_THRESHOLD && s_armed && (now - s_last_step_ms) >= STEP_MIN_MS) {
        s_steps++;
        s_last_step_ms = now;
        s_armed = 0;

        if ((s_steps % 10) == 0) {
            pedometer_save();
        }
    }
}

uint32_t pedometer_steps(void)
{
    return s_steps;
}

uint32_t pedometer_distance_m(void)
{
    /* 步长按 0.7m 估算 */
    return (s_steps * 7U) / 10U;
}

uint16_t pedometer_calories(void)
{
    /* 约 0.04 kcal/步 */
    return (uint16_t)((s_steps * 4U) / 100U);
}

void pedometer_reset(void)
{
    s_steps = 0;
    s_armed = 0;
    s_last_step_ms = millis();
    pedometer_save();
}
