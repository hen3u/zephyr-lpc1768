#define DT_DRV_COMPAT nxp_lpc_gpio_port

#include <zephyr/drivers/gpio.h>
#include <zephyr/device.h>

#define LPC17XX_GPIO_BASE 0x2009C000UL

struct gpio_lpc17xx_config {
    struct gpio_driver_config common;
    uint32_t port_idx;
};

struct gpio_lpc17xx_data {
    struct gpio_driver_data common;
};

static int gpio_lpc17xx_init(const struct device *dev)
{
    return 0;
}

static int gpio_lpc17xx_config_pin(const struct device *dev, gpio_pin_t pin, gpio_flags_t flags)
{
    const struct gpio_lpc17xx_config *config = dev->config;
    uint32_t port_base = LPC17XX_GPIO_BASE + (config->port_idx * 0x20);
    
    volatile uint32_t *fiodir = (volatile uint32_t *)(port_base + 0x00);
    volatile uint32_t *fioset = (volatile uint32_t *)(port_base + 0x18);
    volatile uint32_t *fioclr = (volatile uint32_t *)(port_base + 0x1C);

    if (flags & GPIO_OUTPUT) {
        *fiodir |= BIT(pin);
        if (flags & GPIO_OUTPUT_INIT_HIGH) {
            *fioset = BIT(pin);
        } else if (flags & GPIO_OUTPUT_INIT_LOW) {
            *fioclr = BIT(pin);
        }
    } else {
        *fiodir &= ~BIT(pin);
    }
    return 0;
}

static int gpio_lpc17xx_port_set_masked_raw(const struct device *dev, gpio_port_pins_t mask, gpio_port_value_t value)
{
    const struct gpio_lpc17xx_config *config = dev->config;
    uint32_t port_base = LPC17XX_GPIO_BASE + (config->port_idx * 0x20);
    
    volatile uint32_t *fioset = (volatile uint32_t *)(port_base + 0x18);
    volatile uint32_t *fioclr = (volatile uint32_t *)(port_base + 0x1C);

    *fioset = value & mask;
    *fioclr = (~value) & mask;
    return 0;
}

static int gpio_lpc17xx_port_get_raw(const struct device *dev, gpio_port_value_t *value)
{
    const struct gpio_lpc17xx_config *config = dev->config;
    uint32_t port_base = LPC17XX_GPIO_BASE + (config->port_idx * 0x20);
    
    volatile uint32_t *fiopin = (volatile uint32_t *)(port_base + 0x14);
    *value = *fiopin;
    return 0;
}

static int gpio_lpc17xx_port_toggle_bits(const struct device *dev, gpio_port_pins_t pins)
{
    const struct gpio_lpc17xx_config *config = dev->config;
    uint32_t port_base = LPC17XX_GPIO_BASE + (config->port_idx * 0x20);
    
    volatile uint32_t *fiopin = (volatile uint32_t *)(port_base + 0x14);
    *fiopin ^= pins;
    return 0;
}

static const struct gpio_driver_api gpio_lpc17xx_api = {
    .pin_configure = gpio_lpc17xx_config_pin,
    .port_get_raw = gpio_lpc17xx_port_get_raw,
    .port_set_masked_raw = gpio_lpc17xx_port_set_masked_raw,
    .port_toggle_bits = gpio_lpc17xx_port_toggle_bits,
};

#define GPIO_LPC17XX_INIT(inst) \
    static const struct gpio_lpc17xx_config gpio_lpc17xx_config_##inst = { \
        .common = { \
            .port_pin_mask = 0xFFFFFFFF, \
        }, \
        .port_idx = DT_INST_REG_ADDR(inst), \
    }; \
    static struct gpio_lpc17xx_data gpio_lpc17xx_data_##inst; \
    DEVICE_DT_INST_DEFINE(inst, \
                        gpio_lpc17xx_init, \
                        NULL, \
                        &gpio_lpc17xx_data_##inst, \
                        &gpio_lpc17xx_config_##inst, \
                        PRE_KERNEL_1, \
                        CONFIG_GPIO_INIT_PRIORITY, \
                        &gpio_lpc17xx_api);

DT_INST_FOREACH_STATUS_OKAY(GPIO_LPC17XX_INIT)