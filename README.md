# Locked card

> A lock against prying eyes, not a safe: the PIN is kept on the screen and in Home Assistant (as the screen's text
> entity **Locked card PIN**), and anyone with your Home Assistant can see the numbers there.

A [Custom card](https://github.com/StofLE/tessera-plugin-custom-card) behind a PIN, for a Tessera screen. The tile
shows a lock until someone types the right PIN; then it draws the card as the Custom card does: values, bars, rows and
rings. For numbers not everyone in the house should see: money, health, a child's screen time.

It shows any sensor with an `elements` attribute in the Custom card's format: a template sensor of your own, or an app
that sends such cards (the [Budget](https://github.com/avagomdx/budgets) app does, for example).

## What it looks like

On a 4-inch Guition screen (480 × 480). These are illustrations: Tessera draws the real tiles with its own fonts and
layout, so the details differ.

| Locked | The keypad (a tap on a locked tile) |
|---|---|
| <img src="docs/screenshots/locked.png" width="300" alt="Two locked tiles: a lock, Locked, Tap to unlock"> | <img src="docs/screenshots/keypad.png" width="300" alt="A phone's passcode keypad: round keys with their letters, Back and OK as blue words, two of four digits typed"> |
| **Wrong PIN** | **Unlocked** (the same page after the right PIN) |
| <img src="docs/screenshots/wrong-pin.png" width="300" alt="The passcode keypad with every dot in red, saying Wrong PIN"> | <img src="docs/screenshots/unlocked.png" width="300" alt="The tile unlocked, with 0:45 and an open lock in its top right corner until it locks again"> |

## Set up

1. In the Tessera app: **Plugins → Add with a link**, and paste the link of this repository.
2. Add **Locked card** to your screen. Tessera builds the screen's firmware again (a few minutes).
3. In **Layout**, add a **Locked card** tile and pick a sensor with `elements` under **Entity**.
4. Set the PIN once for the whole screen: on the screen's **Plugins** tab, open **Locked card** and fill in
   **Screen PIN** (4 to 8 digits) under **Settings**. It takes effect at once, without a build.
5. Optional, per tile: how long it stays open under **Lock after** (60 seconds by default), and a **Group**.
6. **Save & send**.

## Groups: a PIN per page

Tiles with the same **Group** open together. Give every tile of a page the same group (say `Money`), and fill in an
**Own PIN** in one of them: that PIN opens that group only. Another page gets another group, with another PIN or with
none (then the screen's PIN opens it). Tiles without a group are the screen's group and open with the **Screen PIN**.

## How it works

- A locked tile shows a lock, **Locked** and **Tap to unlock**. A tap opens the keypad.
- The right PIN opens every tile of the same group, on every page, without pressing OK.
- They lock again after **Lock after**, and at once when the screen goes to standby.
- A tap on an open tile shows its parts large, as on the Custom card. That card closes when the lock comes back.
- Five wrong PINs in a row: the keypad waits 30 seconds.
- No PIN at all (no **Own PIN** in its group, no **Screen PIN**): the tile is a plain Custom card.

The format of `elements` is the Custom card's: see [its README](https://github.com/StofLE/tessera-plugin-custom-card).

## Good to know

- Show such sensors only on Locked card tiles. A Custom card tile with the same sensor shows them without a lock.
- A plugin cannot lock other tiles or pages (Tessera does not allow it), so this tile is the lock.
- Typing the same digit twice very fast can count as one tap; a short pause between the two helps.
