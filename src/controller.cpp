#include "controller.h"
#include <zephyr/input/input.h>
#include <stdexcept>

#define DISPLAY_HEIGHT    (DT_PROP(DT_CHOSEN(zephyr_display), height))
#define DISPLAY_WIDTH     (DT_PROP(DT_CHOSEN(zephyr_display), width))

static struct {
	size_t x;
	size_t y;
	bool pressed;
} touch_point;

static void touch_event_callback(struct input_event *evt, void *user_data)
{
	if (evt->code == INPUT_ABS_X) {
		touch_point.x = evt->value;
	}
	if (evt->code == INPUT_ABS_Y) {
		touch_point.y = evt->value;
	}
	if (evt->code == INPUT_BTN_TOUCH) {
		touch_point.pressed = evt->value;
	}
}

static const struct device *const touch_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_touch));
INPUT_CALLBACK_DEFINE(touch_dev, touch_event_callback, NULL);

Controller::Controller() {
    button_radius = 30;
    button_gap = 15;
    button_a = Rect{DISPLAY_WIDTH - 2 * (button_radius + button_gap),
                    DISPLAY_HEIGHT - button_radius,
                    button_radius,
                    button_radius};
    button_b = Rect{DISPLAY_WIDTH - (button_radius + button_gap),
                    DISPLAY_HEIGHT - button_radius,
                    button_radius,
                    button_radius};
    button_start = Rect{DISPLAY_WIDTH / 2 + button_gap / 2, DISPLAY_HEIGHT - button_radius, button_radius, button_radius};
    button_select = Rect{DISPLAY_WIDTH / 2 - (button_radius + button_gap / 2), DISPLAY_HEIGHT - button_radius, button_radius, button_radius};

    dpad_size = button_radius;
    dpad_x = 0;
    dpad_y = DISPLAY_HEIGHT - 3 * button_radius;

    dpad_up = Rect{dpad_x + dpad_size, dpad_y, dpad_size, dpad_size};
    dpad_down = Rect{dpad_x + dpad_size, dpad_y + 2 * dpad_size, dpad_size, dpad_size};
    dpad_left = Rect{dpad_x, dpad_y + dpad_size, dpad_size, dpad_size};
    dpad_right = Rect{dpad_x + 2 * dpad_size, dpad_y + dpad_size, dpad_size, dpad_size};

	if (!device_is_ready(touch_dev)) {
        throw std::runtime_error("Touch device not ready");
	}
}

void Controller::draw_buttons(Zephyr_Renderer& renderer) const{
    renderer.draw_circle(button_a.x + button_a.w/2,
                          button_a.y + button_a.h/2,
                          button_a.w/2,
                          0xF800); // A button
    renderer.draw_circle(button_b.x + button_b.w/2, button_b.y + button_b.h/2, button_b.w/2, 0xF800); // B button
    renderer.draw_circle(button_start.x + button_start.w/2, button_start.y + button_start.h/2, button_start.w/2, 0x07E0); // Start button
    renderer.draw_circle(button_select.x + button_select.w/2, button_select.y + button_select.h/2, button_select.w/2, 0x07E0); // Select button

    renderer.draw_rectangle(dpad_up.x, dpad_up.y, dpad_up.w, dpad_up.h, 0x8410); // Up
    renderer.draw_rectangle(dpad_down.x, dpad_down.y, dpad_down.w, dpad_down.h, 0x8410); // Down
    renderer.draw_rectangle(dpad_left.x, dpad_left.y, dpad_left.w, dpad_left.h, 0x8410); // Left
    renderer.draw_rectangle(dpad_right.x, dpad_right.y, dpad_right.w, dpad_right.h, 0x8410); // Right
}

void Controller::handle_button_presses(IO_Registers& io) const {
    if (!touch_point.pressed) {
        io.clear_buttons();
        return;
    }

    size_t const x = touch_point.x;
    size_t const y = touch_point.y;

    struct ButtonMap {
        const Rect* rect;
        IO_Registers::buttons btn;
    };
    const ButtonMap button_map[] = {
        {&button_a,         IO_Registers::BUTTON_A},
        {&button_b,         IO_Registers::BUTTON_B},
        {&button_start,     IO_Registers::BUTTON_START},
        {&button_select,    IO_Registers::BUTTON_SELECT},
        {&dpad_up,          IO_Registers::BUTTON_UP},
        {&dpad_down,        IO_Registers::BUTTON_DOWN},
        {&dpad_left,        IO_Registers::BUTTON_LEFT},
        {&dpad_right,       IO_Registers::BUTTON_RIGHT},
    };
    for (const auto& entry : button_map) {
        if (entry.rect->contains(x, y)) {
            io.set_button(0U, entry.btn);
        } else {
            io.clear_button(0U, entry.btn);
        }
    }
}
