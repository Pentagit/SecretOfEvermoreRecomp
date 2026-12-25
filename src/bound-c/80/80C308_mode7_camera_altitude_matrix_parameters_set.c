/*
 * $80:C308 mode7_camera_altitude_matrix_parameters_set (knowledge entry of that name), RTL, 16-bit A, X, Y, and
 * $80:C35E mode7_camera_altitude_zoom_perspective_calc, RTL, which calls it.
 *
 * Where the vehicle is on the world map during a scripted flight. The names say altitude; the code only moves a point:
 * $0E72 is the flight's progress, 0 at the departure tile ($0E74, $0E75), $0100 and more at the arrival tile ($0E76,
 * $0E77), and in between the point on the straight line, (arrival * t + departure * (256 - t)) / 256. The result is the
 * tile's centre in pixels (tile * 16 + 8, 11 bits) in $14AC, $14AE.
 *   - The products come from the multiplier, 8-bit tile x 8-bit t; their sum >> 4 is the pixel.
 *   - The first product of each axis is read back (LDX $4216) after the next factor's DEC; EOR, and only then the
 *     second pair is written: that order is kept.
 *   - $C35E: in flight state 4 (the second leg) the progress runs $0100..$01FF; it takes $0100 off for the call.
 *
 * SOE_FUZZ_WRAM(0x0E72, 2)
 * SOE_FUZZ_WRAM(0x0E74, 4)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   mode7_camera_altitude_zoom_perspective_calc ($80C35E) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  104 instructions (218 bytes)
 * - Compiled C ASM:   103 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   1.0x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      d46adf3d0b4948e8
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define FLIGHT_STATE_SECOND_LEG 0x0004u
#define PROGRESS_ARRIVED        0x0100u
#define TILE_CENTRE             0x0008u
#define WORLD_PIXEL_MASK        0x07FFu

#define REG_WRMPYA 0x004202u
#define REG_WRMPYB 0x004203u
#define REG_RDMPYL 0x004216u

/** CLC; ADC #8; AND #$07FF: a tile's left (or top) edge in pixels to its centre, inside the 2,048-pixel world. */
static uint16_t tile_centre(soe_regs r, uint16_t edge)
{
    uint16_t centre;

    soe_carry(r, false);
    centre = soe_adc16(r, edge, TILE_CENTRE) & WORLD_PIXEL_MASK;
    soe_nz16(r, centre);
    return centre;
}

/**
 * @brief One axis of the point between departure and arrival, through the multiplier.
 * @param arrival, departure the tile's WRAM address on this axis (a byte each).
 * @return arrival * t + departure * (256 - t), which is 256 times the tile. X keeps the first product.
 */
static uint16_t blend_tiles(soe_regs r, uint16_t arrival, uint16_t departure)
{
    uint8_t t;

    soe_io_write8(REG_WRMPYA, (uint8_t)r->a);               /* t, loaded by the caller */
    soe_io_write8(REG_WRMPYB, ABS8(r, arrival));
    t = ABS8(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR);
    r->x = soe_io_read16(REG_RDMPYL);
    soe_io_write8(REG_WRMPYA, (uint8_t)((t - 1) ^ 0xFF));   /* 256 - t */
    soe_io_write8(REG_WRMPYB, ABS8(r, departure));
    soe_carry(r, false);
    return soe_adc16(r, r->x, soe_io_read16(REG_RDMPYL));
}

SOE_BIND(mode7_camera_altitude_matrix_parameters_set, 0x80C308, RTL)
{
    uint16_t progress;

    SOE_AT(0xC308);
    progress = ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR);

    if (progress == 0) {
        SOE_AT(0xC338);
        ABS16(r, MODE7_CAMERA_WORLD_X_ADDR) = tile_centre(r, (uint16_t)((ABS16(r, MODE7_DEPARTURE_MAP_X_ADDR) & 0x00FF) << 4));
        r->a = tile_centre(r, (uint16_t)(ABS16(r, MODE7_DEPARTURE_MAP_Y_ADDR) << 4));
        ABS16(r, MODE7_CAMERA_WORLD_Y_ADDR) = r->a;
        return;
    }
    SOE_AT(0xC30D);
    if (!((uint16_t)(progress - PROGRESS_ARRIVED) & 0x8000)) {
        SOE_AT(0xC312);
        ABS16(r, MODE7_CAMERA_WORLD_X_ADDR) = tile_centre(r, (uint16_t)((ABS16(r, MODE7_ARRIVAL_MAP_X_ADDR) & 0x00FF) << 4));
        r->a = tile_centre(r, (uint16_t)(ABS16(r, MODE7_ARRIVAL_MAP_Y_ADDR) << 4));
        ABS16(r, MODE7_CAMERA_WORLD_Y_ADDR) = r->a;
        return;
    }
    SOE_AT(0xC37A);
    r->a = progress;
    ABS16(r, MODE7_CAMERA_WORLD_X_ADDR) =
        tile_centre(r, (uint16_t)(blend_tiles(r, MODE7_ARRIVAL_MAP_X_ADDR, MODE7_DEPARTURE_MAP_X_ADDR) >> 4));
    r->a = ABS8(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR);
    r->a = tile_centre(r, (uint16_t)(blend_tiles(r, MODE7_ARRIVAL_MAP_Y_ADDR, MODE7_DEPARTURE_MAP_Y_ADDR) >> 4));
    ABS16(r, MODE7_CAMERA_WORLD_Y_ADDR) = r->a;
}

SOE_BIND(mode7_camera_altitude_zoom_perspective_calc, 0x80C35E, RTL)
{
    uint16_t progress;

    SOE_AT(0xC35E);
    if (ABS16(r, MODE7_FLIGHT_STATE_ADDR) != FLIGHT_STATE_SECOND_LEG) {
        mode7_camera_altitude_matrix_parameters_set_bind(r);
        return;
    }
    SOE_AT(0xC366);
    progress = ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR);
    SOE_PUSH(0xC369, progress);
    r->a = (uint16_t)(progress - PROGRESS_ARRIVED);
    ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR) = r->a;
    mode7_camera_altitude_matrix_parameters_set_bind(r);
    ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR) = progress;
    r->a = progress;
    soe_nz16(r, progress);                                  /* PLA */
}
