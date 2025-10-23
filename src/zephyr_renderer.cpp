#include "zephyr_renderer.h"
#include <zephyr/device.h>
#include <zephyr/logging/log.h>
#include <stdexcept>

#define NES_RESOLUTION_X 256
#define NES_RESOLUTION_Y 240
#define DISPLAY_WIDTH     (DT_PROP(DT_CHOSEN(zephyr_display), width))

LOG_MODULE_REGISTER(renderer, LOG_LEVEL_INF);

// Precomputed NES palette in RGB565
static constexpr uint16_t nes_palette_rgb565[64] = {
    0x738E, 0x001F, 0x081F, 0x401F, 0x9029, 0xA800, 0xA880, 0x8800,
    0x4200, 0x03E0, 0x03A0, 0x0360, 0x032A, 0x0000, 0x0000, 0x0000,
    0xBDF7, 0x021F, 0x011F, 0x447F, 0xD81B, 0xE800, 0xF900, 0xEAC0,
    0xD2A0, 0x07E0, 0x07C0, 0x07C8, 0x07B2, 0x0000, 0x0000, 0x0000,
    0xFFFF, 0x2D9F, 0x499F, 0x7A1F, 0xFA1F, 0xF91B, 0xF900, 0xFEA0,
    0xFEC0, 0xBFE0, 0x47E0, 0x47F2, 0x07FF, 0x8410, 0x0000, 0x0000,
    0xFFFF, 0xB5BF, 0xBDF7, 0xDDF7, 0xFDF7, 0xFDF2, 0xF7D0, 0xFFB0,
    0xFEC8, 0xBFF8, 0xBFFB, 0xBFFF, 0x07FF, 0xFDF7, 0x0000, 0x0000
};

inline uint16_t nes_color_to_rgb565(uint8_t nes_color) {
    return nes_palette_rgb565[nes_color & 0x3F];
}

Zephyr_Renderer::Zephyr_Renderer() {
	struct display_capabilities capabilities;

	display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
	if (!device_is_ready(display_dev)) {
        throw std::runtime_error("Display device not ready");
	}

	display_get_capabilities(display_dev, &capabilities);

	switch (capabilities.current_pixel_format) {
        case PIXEL_FORMAT_RGB_565:
            bytes_per_pixel = 2;
            break;
        default:
            throw std::runtime_error("Unsupported pixel format");
	}

    buf_size = NES_RESOLUTION_X * NES_RESOLUTION_Y * bytes_per_pixel;

    buf = (uint8_t*)k_malloc(buf_size);

    if (!buf) {
        throw std::runtime_error("Failed to allocate display buffer");
    }

    buf_desc.buf_size = bytes_per_pixel;
	buf_desc.pitch = 1;
	buf_desc.width = 1;
	buf_desc.height = 1;

    // Clear display
    for (uint16_t y = 0; y < capabilities.y_resolution; ++y) {
        for (uint16_t x = 0; x < capabilities.x_resolution; ++x) {
            uint16_t const bg = 0x0000;
            display_write(display_dev, x, y, &buf_desc, &bg);
        }
    }

    buf_desc.buf_size = buf_size;
    buf_desc.pitch = NES_RESOLUTION_X;
    buf_desc.width = NES_RESOLUTION_X;
    buf_desc.height = NES_RESOLUTION_Y;

	display_blanking_off(display_dev);
}

Zephyr_Renderer::~Zephyr_Renderer() {
    k_free(buf);
}

void Zephyr_Renderer::prepare() {
    memset(buf, 0, buf_size);
}

void Zephyr_Renderer::draw_pixel(uint16_t x, uint16_t y, uint8_t color) {
    uint16_t const c = nes_color_to_rgb565(color);
    size_t idx = (y * buf_desc.width + x) * bytes_per_pixel;
    *(uint16_t*)&buf[idx] = c;
}

void Zephyr_Renderer::flush() {
    display_write(display_dev, DISPLAY_WIDTH/2 - NES_RESOLUTION_X/2, 0, &buf_desc, buf);
}

void Zephyr_Renderer::draw_rectangle(uint16_t x, uint16_t y,
                                     uint16_t width, uint16_t height,
                                     uint32_t color) {
    struct display_buffer_descriptor rect_desc;
    rect_desc.buf_size = sizeof(color);
    rect_desc.pitch = 1;
    rect_desc.width = 1;
    rect_desc.height = 1;

    for (uint16_t j = 0; j < height; ++j) {
        for (uint16_t i = 0; i < width; ++i) {
            display_write(display_dev, x + i, y + j, &rect_desc, &color);
        }
    }
}

void Zephyr_Renderer::draw_circle(uint16_t center_x, uint16_t center_y,
                                  uint16_t radius,
                                  uint32_t color) {
    struct display_buffer_descriptor pixel_desc;
    pixel_desc.buf_size = sizeof(color);
    pixel_desc.pitch = 1;
    pixel_desc.width = 1;
    pixel_desc.height = 1;

    for (int16_t y = -radius; y <= radius; y++) {
        for (int16_t x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius) {
                display_write(display_dev, center_x + x, center_y + y, &pixel_desc, &color);
            }
        }
    }
}
