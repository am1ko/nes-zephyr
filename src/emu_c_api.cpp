#include <array>
#include "emu_c_api.h"
#include "emu.h"
#include "cpu.h"
#include "ppu.h"
#include "bus.h"
#include "bus_ppu.h"
#include "ram.h"
#include "rom.h"
#include "rom_parser_raw.h"
#include "io_registers.h"
#include "zephyr_renderer.h"
#include "rom/rom_data.h"
#include "controller.h"

static constexpr std::size_t CPU_RAM_SIZE = (2*1024);
static constexpr std::size_t PPU_RAM_SIZE = (2*1024);
static constexpr std::size_t OAM_SIZE     = (256);
static constexpr std::size_t PAL_RAM_SIZE = 32;

static std::array<uint8_t, CPU_RAM_SIZE> cpu_ram_storage;
static std::array<uint8_t, PPU_RAM_SIZE> ppu_ram_storage;
static std::array<uint8_t, PAL_RAM_SIZE> pal_ram_storage;
static std::array<uint8_t, CHR_ROM_SIZE> chr_rom_storage;
static std::array<uint8_t, PRG_ROM_SIZE> prg_rom_storage_lower;
static std::array<uint8_t, PRG_ROM_SIZE> prg_rom_storage_upper;
static std::array<uint8_t, OAM_SIZE>     oam_storage;

static unsigned ppu_cycles;

struct EmuBundle {
    ROM<PRG_ROM_SIZE> prg_rom_lower;
    ROM<PRG_ROM_SIZE> prg_rom_upper;
    ROM<CHR_ROM_SIZE> chr_rom;
    RAM<CPU_RAM_SIZE> cpu_ram;
    RAM<PPU_RAM_SIZE> ppu_ram;
    RAM<PAL_RAM_SIZE> pal_ram;
    RAM<OAM_SIZE> oam;
    IO_Registers io_registers;
    Zephyr_Renderer renderer;
    BusPpu ppu_bus;
    Ppu ppu;
    Bus bus;
    Cpu cpu;
    Emu emu;
    Controller controller;

    EmuBundle() :
        prg_rom_lower(prg_rom_storage_lower),
        prg_rom_upper(prg_rom_storage_upper),
        chr_rom(chr_rom_storage),
        cpu_ram(cpu_ram_storage),
        ppu_ram(ppu_ram_storage),
        pal_ram(pal_ram_storage),
        oam(oam_storage),
        io_registers(),
        renderer(),
        ppu_bus(ppu_ram, pal_ram, chr_rom),
        ppu(ppu_bus, oam, renderer),
        bus(cpu_ram, prg_rom_lower, prg_rom_upper, ppu, io_registers),
        cpu(bus),
        emu(cpu, ppu),
        controller()
    {
        ROM_parser_raw rom_parser(rom_data, rom_len);

        assert(rom_parser.num_prg_rom_banks < 3);
        assert(rom_parser.num_chr_rom_banks == 1);

        rom_parser.write_chr_rom(0U, chr_rom_storage);
        rom_parser.write_prg_rom(0U, prg_rom_storage_lower);

        if (rom_parser.num_prg_rom_banks == 2) {
            rom_parser.write_prg_rom(1U, prg_rom_storage_upper);
        }
        else {
            rom_parser.write_prg_rom(0U, prg_rom_storage_upper);
        }

        controller.draw_buttons(renderer);
        emu.reset();
    }

    ~EmuBundle() {
    }
};

extern "C" {

EmuHandle emu_create() {
    return new EmuBundle();
}

void emu_destroy(EmuHandle handle) {
    delete static_cast<EmuBundle*>(handle);
}

void emu_run(EmuHandle handle) {
    auto* bundle = static_cast<EmuBundle*>(handle);

    bundle->controller.handle_button_presses(bundle->io_registers);

    while(1) {
        int const ret = bundle->emu.tick();

        unsigned ppu_cycles_old = ppu_cycles;
        ppu_cycles = (ppu_cycles + ret*3U) % 341U;
        if (ppu_cycles < ppu_cycles_old) break;
    }
}

}
