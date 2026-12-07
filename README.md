# Locked card

> A lock against prying eyes, not a safe: the PIN travels to the screen with the tile's settings, and anyone with your
> Home Assistant can see the numbers there.

A [Custom card](https://github.com/StofLE/tessera-plugin-custom-card) behind a PIN, for a Tessera screen. The tile
shows a lock until someone types the right PIN; then it draws the card as the Custom card does: values, bars, rows and
rings. For numbers not everyone in the house should see: money, health, a child's screen time.

It shows any sensor with an `elements` attribute in the Custom card's format: a template sensor of your own, or an app
that sends such cards (the [Budget](https://github.com/avagomdx/budgets) app does, for example).

## Set up

1. In the Tessera app: **Plugins → Add with a link**, and paste the link of this repository.
2. Add **Locked card** to your screen. Tessera builds the screen's firmware again (a few minutes).
3. In **Layout**, add a **Locked card** tile and pick a sensor with `elements` under **Entity**.
4. Fill in a **PIN** (4 to 8 digits) and how long it stays open under **Lock after** (60 seconds by default).
5. **Save & send**.

Give every Locked card tile the same PIN: one right PIN opens them all.

## How it works

- A locked tile shows a lock, **Locked** and **Tap to unlock**. A tap opens the keypad.
- The right PIN opens every Locked card tile on the screen, without pressing OK.
- They lock again after **Lock after**, and at once when the screen goes to standby.
- A tap on an open tile shows its parts large, as on the Custom card. That card closes when the lock comes back.
- Five wrong PINs in a row: the keypad waits 30 seconds.
- No PIN filled in: the tile is a plain Custom card.

The format of `elements` is the Custom card's: see [its README](https://github.com/StofLE/tessera-plugin-custom-card).

## Good to know

- Show such sensors only on Locked card tiles. A Custom card tile with the same sensor shows them without a lock.
- A plugin cannot lock other tiles or pages (Tessera does not allow it), so this tile is the lock.
- Typing the same digit twice very fast can count as one tap; a short pause between the two helps.
