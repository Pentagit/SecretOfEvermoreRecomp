-- God mode for MesenCE 2.2.1: the recomp mod soe.practice.god_mode (src/soe_god_mode.c) as a Lua script.
-- Docs: docs/mods/god-mode.md. Load it in Mesen's Script Window (Debug > Script Window > Open) with the US ROM running.
--
-- The Atlas glitch with its invincibility, all alchemy, weapons, items and money, level 99: raised every field frame,
-- never lowered. The settings below are the mod's options; change them here.
--
-- Same rules, same order, same moment as the recomp: when the CPU reaches $8E:E45C (per_frame_field_tick's JSL
-- script_scheduler_pass), so both write the same WRAM at the same instruction (tools/compare --mesen-lua).
do
  local ATLAS = "strong"                           -- strong (at every charge), glitch (as the real one), off
  local INVINCIBLE, ALCHEMY, WEAPONS, ITEMS, LEVEL, NOCLIP = true, true, true, true, true, false
  local WINDWALKER = true                          -- press and release Start in the field: fly, B lands at a fire pit

  local wram, rom = emu.memType.snesWorkRam, emu.memType.snesPrgRom
  local BOY, DOG = 0x4E89, 0x4F37
  local BAZOOKA = 13

  local function r8(a) return emu.read(a, wram, false) end
  local function w8(a, v) emu.write(a, v & 0xFF, wram) end
  local function r16(a) return r8(a) | (r8(a + 1) << 8) end
  local function w16(a, v) w8(a, v); w8(a + 1, v >> 8) end
  local function w24(a, v) w16(a, v); w8(a + 2, v >> 16) end
  local function raise(a, top) if r8(a) < top then w8(a, top) end end
  local function rom8(a) return emu.read((a & 0x3F0000) | (a & 0xFFFF), rom, false) end
  local function rom16(a) return rom8(a) | (rom8(a + 1) << 8) end

  local function ring_find(v)
    for i = 0, 8 do if r8(0x0AD2 + i) == v then return 0x0AD2 + i end end
  end

  local function alchemy()
    for f = 0, 34 do
      local a = 0x2258 + (f >> 3)
      w8(a, r8(a) | (1 << (f & 7)))
      if r16(0x2F98 + 2 * f) < 9 then w16(0x2F98 + 2 * f, 9); w16(0x2F52 + 2 * f, 0) end
    end
    for i = 0, 21 do raise(0x22FF + i, 99) end
    for _, formula in ipairs({ 0x2C, 0x30, 0x18, 0x0A, 0x44, 0x36, 0x3E, 0x2A, 0x38 }) do
      local empty = ring_find(0xFF)
      if empty and not ring_find(formula) then w8(empty, formula) end
    end
  end

  local function weapons()
    w8(0x22DA, r8(0x22DA) | 0xFE); w8(0x22DB, r8(0x22DB) | 0x3F)
    for w = 1, BAZOOKA - 1 do
      if r16(0x0ADD + 2 * w) < 0x0300 then
        w16(0x0ADD + 2 * w, 0x0300)
        if r16(0x0ABA) == 2 * w then w16(0x1434, 0xFFFF) end      -- the field loads the weapon in hand again
      end
    end
    for i = 0, 2 do raise(0x2345 + i, 99) end
    if r16(0x0B07) < 0x0300 then w16(0x0B07, 0x0300); w16(0x0A9C, 0x0C00) end
  end

  local function items()                                          -- returns whether a charm is new
    local new = false
    for i, bits in ipairs({ 0xE0, 0xFF, 0x07 }) do
      local a = 0x2260 + i
      if (r8(a) & bits) ~= bits then new = true end
      w8(a, r8(a) | bits)
    end
    for i = 0, 6 do raise(0x2315 + i, 6) end
    if r8(0x234A) == 0 then w8(0x234A, 99) end
    raise(0x231C, r8(0x234A))                                     -- Call Beads up to their capacity
    for i = 0, 39 do raise(0x231D + i, 6) end
    for i = 0, 12 do if r16(0x2517 + 2 * i) < 99 then w16(0x2517 + 2 * i, 99) end end
    for _, a in ipairs({ 0x0AC6, 0x0AC9, 0x0ACC, 0x0ACF }) do
      if (r16(a) | (r8(a + 2) << 16)) < 666666 then w24(a, 666666) end
    end
    return new
  end

  local MEMBERS = {
    { record = BOY, level = 0x0A50, xp = 0x0A49, xp_table = 0x8C8BD0 },
    { record = DOG, level = 0x0A9A, xp = 0x0A93, xp_table = 0x8C8CFC },
  }

  local function levels()                                         -- returns whether a level rose
    local rose = false
    for _, who in ipairs(MEMBERS) do
      if r16(who.level) < 99 then
        local xp = who.xp_table + 3 * 98
        w16(who.level, 99)
        w24(who.xp, rom16(xp) | (rom8(xp + 2) << 16))
        w24(who.record + 0x94, 0xFFFFFF)                          -- no next level
        w16(who.record + 0x2A, 999)                               -- the rebuild cuts it to the maximum
        rose = true
      end
    end
    return rose
  end

  -- The game rebuilds both characters' stats itself for a charm taken ($243D) or lost ($243F); negative: none.
  local function ask_for_stats()
    if (r16(0x243D) & r16(0x243F) & 0x8000) ~= 0 then w16((r8(0x2261) & 0x20) ~= 0 and 0x243D or 0x243F, 0) end
  end

  local start = "up"                                              -- up, alone, spent (another button came with it)

  local function call_windwalker()                                -- the game's flight script $92:DC02 in a free slot
    local held, halted = r16(0x0EC6), (r8(BOY + 0x10) & 0x21) ~= 0
    if (held & 0x1000) ~= 0 then
      if held ~= 0x1000 or halted then start = "spent" elseif start == "up" then start = "alone" end
      return
    end
    local released = start == "alone"
    start = "up"
    if not released or halted then return end
    local slot = 0x28FC
    while r16(slot + 3) ~= 0 do
      slot = slot + 79
      if slot == 0x28FC + 20 * 79 then return end
    end
    local money = r8(0x2348)
    w16(0x237D, money == 0 and 0 or money == 3 and 3 or 4)
    for i = 0, 78 do w8(slot + i, 0) end
    w16(slot, 0xDC02); w8(slot + 2, 0x92); w16(slot + 3, 2)
    local last = r16(0x86)
    w16(0x2F28 + last, slot); w16(0x2F28 + last + 2, 0); w16(0x86, last + 2)
    emu.displayMessage("Cheats", "Windwalker")
  end

  emu.addMemoryCallback(function()
    if ALCHEMY then alchemy() end
    if WEAPONS then weapons() end
    local new_charm = ITEMS and items()
    local rose = LEVEL and levels()
    if new_charm or rose then ask_for_stats() end
    if rose then emu.displayMessage("Cheats", "God mode") end
    for i, rec in ipairs({ BOY, DOG }) do
      if ATLAS ~= "off" then
        local attack = ATLAS == "strong" and 3000 or 0xEFFF
        w16(i == 1 and 0x0A3F or 0x0A89, attack); w16(i == 1 and 0x0A41 or 0x0A8B, 0xEFFF)
        w16(rec + 0xA0, attack); w16(rec + 0xA2, 0xEFFF)
      end
      if INVINCIBLE then w8(rec + 0x14, r8(rec + 0x14) | 0x08) end
      if NOCLIP then w8(rec + 0x11, r8(rec + 0x11) | 0x04) end
    end
    if WINDWALKER then call_windwalker() end
  end, emu.callbackType.exec, 0x8EE45C, 0x8EE45C, emu.cpuType.snes, emu.memType.snesMemory)
end
