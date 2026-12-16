#include "board.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "led_strip.h"
#include "core.h"
#include "pins.h"
#include "setup.h"
#include "usbkbd.h"
#include "wifi.h"

static const char *TAG = "board";
static bool usb_host;
static led_strip_handle_t led;
static void (*on_mode)(void);

bool board_mode_held(void)
{
    gpio_config_t in = {.pin_bit_mask = 1ULL << PIN_MODE, .mode = GPIO_MODE_INPUT, .pull_up_en = GPIO_PULLUP_ENABLE};
    gpio_config(&in);
    vTaskDelay(pdMS_TO_TICKS(20));
    return gpio_get_level(PIN_MODE) == 0;
}

void board_usb(bool host)
{
    usb_host = host;
    gpio_config_t out = {.pin_bit_mask = (1ULL << PIN_USB_SEL) | (1ULL << PIN_USBA_EN), .mode = GPIO_MODE_OUTPUT};
    gpio_config(&out);
    gpio_set_level(PIN_USB_SEL, host);
    gpio_set_level(PIN_USBA_EN, host);
}

// dim: the light pipe carries it, and the LED is bright
typedef struct { uint8_t r, g, b; } rgb_t;
static const rgb_t CYAN = {0, 24, 32}, AMBER = {40, 14, 0}, VIOLET = {24, 0, 40}, WHITE = {28, 28, 28}, OFF = {0};

static void show(rgb_t c)
{
    static rgb_t now = {1, 1, 1};            // anything but OFF: the first call always writes
    if (!led || (c.r == now.r && c.g == now.g && c.b == now.b)) return;
    now = c;
    led_strip_set_pixel(led, 0, c.r, c.g, c.b);
    led_strip_refresh(led);
}

static void light_task(void *arg)
{
    const rgb_t mode = usb_host ? AMBER : CYAN;
    int held = 0, t = 0;
    bool armed = gpio_get_level(PIN_MODE) != 0;   // held from power-up: not a press until let go
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(50));
        t = (t + 50) % 1000;
        if (setup_active()) show(t % 500 < 250 ? VIOLET : OFF);
        else if (core_busy() || usbkbd_holding()) show(WHITE);
        else if (wifi_up()) show(mode);
        else show(t < 500 ? mode : OFF);

        // MODE: act once on a press held 100 ms
        if (gpio_get_level(PIN_MODE) == 0) {
            if (armed && (held += 50) == 100 && on_mode) on_mode();
        } else {
            held = 0;
            armed = true;
        }
    }
}

void board_start(void (*mode_pressed)(void))
{
    on_mode = mode_pressed;
    gpio_config_t in = {.pin_bit_mask = 1ULL << PIN_MODE, .mode = GPIO_MODE_INPUT, .pull_up_en = GPIO_PULLUP_ENABLE};
    gpio_config(&in);

    led_strip_config_t strip = {
        .strip_gpio_num = PIN_LED,
        .max_leds = 1,
        .led_model = LED_MODEL_SK6812,
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB,
    };
    led_strip_rmt_config_t rmt = {.clk_src = RMT_CLK_SRC_DEFAULT, .resolution_hz = 10 * 1000 * 1000};
    if (led_strip_new_rmt_device(&strip, &rmt, &led) != ESP_OK) {
        ESP_LOGE(TAG, "no status light");
        led = NULL;
    }
    xTaskCreate(light_task, "light", 3072, NULL, 4, NULL);
}
