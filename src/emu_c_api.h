#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef void* EmuHandle;

EmuHandle emu_create();
void emu_destroy(EmuHandle handle);
void emu_run(EmuHandle handle);

#ifdef __cplusplus
}
#endif