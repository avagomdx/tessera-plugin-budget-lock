# Changelog

## 0.4.1 - 2026-12-10
- New screenshots and store picture with the passcode keypad of 0.4.0.

## 0.4.0 - 2026-12-10
- The keypad as a phone's passcode: round keys with the digit large and the letters a phone has under it (ABC, DEF,
  ...); Back and OK as words in the screen's blue, without a key's round. A tapped key lights up, a word turns a shade.
- The parts of an open tile, large over the page, on one rounded panel, as a phone's list.

## 0.3.2 - 2026-12-09
- The time until the lock comes back stands in the corner each tile chooses (top right, top left, bottom right or
  bottom left), or nowhere: the tile option Time until it locks takes the place of the switch of 0.3.1.

## 0.3.1 - 2026-12-09
- The pill with the time until the lock comes back is a tile option, Show the time until it locks (on by default), so
  each tile has it or not.

## 0.3.0 - 2026-12-08
- While a tile with a PIN is open, a small pill in its top right corner shows an open lock and how long until it locks
  again (0:45), the last ten seconds in red. A tap on it locks the group at once.
- A wrong PIN fills every dot in red until the next key.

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
