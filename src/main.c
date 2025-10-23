#include "emu_c_api.h"

int main(void)
{
    EmuHandle h = emu_create();

	while (1) {
        emu_run(h);
	}

	return 0;
}
