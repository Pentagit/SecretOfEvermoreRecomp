# A Hotkey on the `#` Key Is Lost

**Kind:** bug. **Where:** `runner/src/util.c`, `NextLineStripComments`.

**What main does:** the launcher writes `SDL_GetKeyName`, which is `#` for that key (its own key on QWERTZ); the reader cuts
every line at the first `#`, so `Turbo = #` reads as unbound, without an error (found 2026-11-09).

**Our glue:** nothing (the owner's choice: the fix belongs in the reader).

**Proposal:** only a `#` that starts a line starts a comment, or the writer quotes the name and the reader unquotes it.
