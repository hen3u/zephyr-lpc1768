#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#define NUM_LEDS 4

/* Retrieve the GPIO specifications from the Devicetree aliases */
static const struct gpio_dt_spec leds[NUM_LEDS] = {
	GPIO_DT_SPEC_GET(DT_NODELABEL(led1), gpios),
	GPIO_DT_SPEC_GET(DT_NODELABEL(led2), gpios),
	GPIO_DT_SPEC_GET(DT_NODELABEL(led3), gpios),
	GPIO_DT_SPEC_GET(DT_NODELABEL(led4), gpios),
};

int main(void)
{
	int ret;

	/* Initialize all 4 LEDs */
	for (size_t i = 0; i < NUM_LEDS; i++) {
		if (!gpio_is_ready_dt(&leds[i])) {
			return -1;
		}

		ret = gpio_pin_configure_dt(&leds[i], GPIO_OUTPUT_ACTIVE);
		if (ret < 0) {
			return -1;
		}
	}

	/* Sequential Blinky Loop */
	while (1) {
		for (size_t i = 0; i < NUM_LEDS; i++) {
			gpio_pin_toggle_dt(&leds[i]);
			k_msleep(100);
		}
		/* Pause before repeating the sequence */
		k_msleep(600);
	}
	return 0;
}
