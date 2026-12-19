/**
 * @brief VID6608 gauge test: needles sweep the full scale one after another
 *
 * Uses the same esp-32-vid6608-rmt library sources as the WiFi firmware.
 * Pins match the Galoped boards (same as built-in Tasmota modules).
 */

#include "esp32_vid6608_rmt.h"

#include "esp_log.h"
#include "sdkconfig.h"

static const char *TAG = "TEST";

// Motor pins: step (f(scx), FA/FB) and direction (CW/CCW, CWA/CWB)
#if CONFIG_IDF_TARGET_ESP32C6
#define M1_STEP GPIO_NUM_14
#define M1_DIR  GPIO_NUM_18
#define M2_STEP GPIO_NUM_19
#define M2_DIR  GPIO_NUM_20
#elif CONFIG_IDF_TARGET_ESP32S3
#define M1_STEP GPIO_NUM_9
#define M1_DIR  GPIO_NUM_11
#define M2_STEP GPIO_NUM_12
#define M2_DIR  GPIO_NUM_13
#elif CONFIG_IDF_TARGET_ESP32
#define M1_STEP GPIO_NUM_26
#define M1_DIR  GPIO_NUM_27
#define M2_STEP GPIO_NUM_32
#define M2_DIR  GPIO_NUM_33
#else
#error "Define motor pins for this target"
#endif

// Scale size: 12 steps per degree
#define M1_STEPS (12 * 320)
#define M2_STEPS (12 * 270)

// Pause between moves
#define PAUSE_MS 500

static void sweep(esp32_vid6608_rmt &motor, int num) {
    int32_t max = motor.getMaxSteps() - 1;

    ESP_LOGI(TAG, "Motor %d: forward to %d", num, (int)max);
    motor.setPos(max);
    vTaskDelay(pdMS_TO_TICKS(100)); // let the driver task pick the move up
    motor.wait(30000);
    vTaskDelay(pdMS_TO_TICKS(PAUSE_MS));

    ESP_LOGI(TAG, "Motor %d: back to 0", num);
    motor.setPos(0);
    vTaskDelay(pdMS_TO_TICKS(100));
    motor.wait(30000);
    vTaskDelay(pdMS_TO_TICKS(PAUSE_MS));
}

extern "C" void app_main(void) {
    ESP_LOGI(TAG, "VID6608 test: motor 1 step=%d dir=%d, motor 2 step=%d dir=%d", M1_STEP, M1_DIR, M2_STEP, M2_DIR);

    // Objects must live forever: driver tasks keep using them
    static esp32_vid6608_rmt m1(esp32_vid6608_rmt::Config{
        .stepPin  = M1_STEP,
        .dirPin   = M1_DIR,
        .maxSteps = M1_STEPS,
    });
    static esp32_vid6608_rmt m2(esp32_vid6608_rmt::Config{
        .stepPin  = M2_STEP,
        .dirPin   = M2_DIR,
        .maxSteps = M2_STEPS,
    });

    ESP_LOGI(TAG, "Zero motor 1");
    m1.zero();
    ESP_LOGI(TAG, "Zero motor 2");
    m2.zero();
    ESP_LOGI(TAG, "Zero done");

    for (uint32_t cycle = 1;; cycle++) {
        ESP_LOGI(TAG, "Cycle %u", (unsigned)cycle);
        sweep(m1, 1);
        sweep(m2, 2);
    }
}
