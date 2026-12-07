# Changelog

## 0.2.1 - 2026-12-07
- The keys of the keypad light up a shade when tapped, as on a phone, and go back a moment later.

## 0.2.0 - 2026-12-07
- One PIN for the whole screen: **Screen PIN** in the plugin's settings (Plugins tab, Locked card, Settings). A tile
  needs no PIN of its own any more.
- Groups: tiles with the same **Group** open together, so a page (or a few) can have a PIN of its own under
  **Own PIN**. Tiles without a group share the screen's group.
- If you filled in a PIN in every tile: it still works, as the PIN of the screen's group.

## 0.1.0 - 2026-12-07
- First version: the Custom card's parts (bars, values, rows, rings) behind a PIN keypad.
- One right PIN unlocks every Locked card tile on the screen, for the time set under **Lock after**; standby locks
  them at once.
- Five wrong PINs in a row: the keypad waits 30 seconds.
