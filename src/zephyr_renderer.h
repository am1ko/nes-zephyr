#pragma once

#include "renderer.h"
#include <zephyr/drivers/display.h>

class Zephyr_Renderer : public Renderer {
    const struct device *display_dev;
	struct display_buffer_descriptor buf_desc;
    uint8_t *buf;
	size_t buf_size;
    size_t bytes_per_pixel;

public:
    Zephyr_Renderer();
    virtual ~Zephyr_Renderer();
    void prepare() override;
    void draw_pixel(uint16_t x, uint16_t y, uint8_t color) override;
    void flush() override;
    void draw_rectangle(uint16_t x, uint16_t y,
                        uint16_t width, uint16_t height,
                        uint32_t color);
    void draw_circle(uint16_t center_x, uint16_t center_y,
                    uint16_t radius,
                    uint32_t color);

};
