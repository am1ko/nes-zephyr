#pragma once
#include "zephyr_renderer.h"
#include "io_registers.h"
#include <cstddef>

struct Rect {
    int x, y, w, h;
    bool contains(int px, int py) const {
        return (px >= x) && (px < x + w) && (py >= y) && (py < y + h);
    }
};

class Controller {
public:
    Rect button_a;
    Rect button_b;
    Rect button_start;
    Rect button_select;
    Rect dpad_up;
    Rect dpad_down;
    Rect dpad_left;
    Rect dpad_right;
    int button_radius;
    int button_gap;
    int dpad_size;
    int dpad_x;
    int dpad_y;

    Controller();
    void draw_buttons(Zephyr_Renderer& renderer) const;
    void handle_button_presses(IO_Registers& io) const;
};
