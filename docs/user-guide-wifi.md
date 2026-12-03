# LED lamp: Wi-Fi setup

[Deutsche Version](anleitung-wlan.md)

This guide explains step by step how to connect to your LED lamp for the first
time and then put it on your home Wi-Fi. No technical knowledge needed.

## Your details

| Detail | Value |
|:-------|-------|
| **Number of LEDs** (filled in before delivery) | ________ |
| **Hostname** (you choose it in step 5; unchanged: `led-signal-basis`) | ________ |

In this guide, **`<hostname>`** stands for the hostname you wrote down here.

## What you need

- the LED lamp with its USB cable and a USB power adapter (e.g. a phone charger)
- a smartphone, tablet or laptop with Wi-Fi
- the **name** of your home Wi-Fi and the **Wi-Fi password**
  (often printed on the back of your router)
- something to write with (paper and pen)

> **Important:** The lamp only works with a **2.4 GHz Wi-Fi**. Most routers
> offer one. If your router shows two networks (e.g. "MyWiFi" and "MyWiFi-5G"),
> use the one **without** "5G".

## Overview

1. Switch the lamp on: it opens a small Wi-Fi of its own.
2. Read the password of that Wi-Fi from the lamp: it is blinked in colors.
3. Join the lamp's Wi-Fi with your phone or laptop.
4. Set the number of LEDs in the browser.
5. Enter your home Wi-Fi in the browser and choose a name for the lamp.
6. Done: the lamp joins your Wi-Fi and twinkles.

## Step 1: Switch the lamp on

Plug the USB cable into the lamp and into the power adapter.

The very first time, the lamp does not know your Wi-Fi yet. So it opens **its
own Wi-Fi** for you to set it up. You can tell because all LEDs **blink white
and in colors together**: the lamp is showing you its password.

## Step 2: Read the password from the lamp

The password has **16 letters**, and each letter is **r**, **g** or **b**:

| Color on the lamp | Letter |
|:------------------|--------|
| 🔴 Red            | **r**  |
| 🟢 Green          | **g**  |
| 🔵 Blue           | **b**  |

16 letters in a row are hard to remember, so the lamp shows them in
**4 groups of 4 letters**. Each group goes like this:

1. **Short white blinks** tell you which group comes next:
   1 × white = group 1, 2 × white = group 2, 3 × white = group 3, 4 × white = group 4.
2. After a short pause, **4 colors** light up one after the other, each for
   about 1 second, with a short dark gap in between. These are the 4 letters
   of this group.
3. A slightly longer pause, then the next group.

After group 4 it starts over with group 1. One full round takes about
40 seconds.

**Tip:** Draw this table first and fill in the letters. If you miss a group,
just wait until it comes round again.

| Group 1 | Group 2 | Group 3 | Group 4 |
|---------|---------|---------|---------|
| _ _ _ _ | _ _ _ _ | _ _ _ _ | _ _ _ _ |

**Example:** You see 1 × white, then red, red, blue, green. So group 1 is
`rrbg`. The whole password then looks like this, for example: `rrbggbrbbgrrgbbr`.

Write the password in **lower case** and **without spaces**.

> The password always stays the same, also after switching the lamp off and
> on. Keep the note in a safe place.

## Step 3: Join the lamp's Wi-Fi

1. Open the **Wi-Fi settings** on your phone or laptop (where you usually pick
   a Wi-Fi).
2. Look for a Wi-Fi whose name starts with **`led_signal_basis-`**, followed
   by four characters, e.g. `led_signal_basis-3F7A`.
3. Tap it and enter the password from step 2.

As soon as you are connected, **the lamp stops blinking the password** and
starts to twinkle in colors. That's how you know the connection worked.

**Notes for phones:**

- Many phones now say "**No internet access**" or ask whether to stay
  connected. That is normal, because the lamp has no internet. Choose
  **"Stay connected"** or **"Yes"**.
- If the page in the next step does not load, switch **mobile data** off for a
  moment. Some phones otherwise try to open the page over the mobile network.

## Step 4: Set the number of LEDs

The lamp needs to know how many LEDs it has. From the factory it is set to
**16**. If [Your details](#your-details) shows a different number, set it here,
otherwise some LEDs stay dark. If it says 16, you can skip this step.

1. Open the **browser** (e.g. Safari, Chrome, Firefox or Edge).
2. Type exactly this into the address bar at the top and confirm:

   **`http://192.168.4.1`**

3. The page **LED-Signal** appears. If it is in German, tap **EN** at the
   top right.
4. Tap **Settings** in the menu at the top, then **LED strip** in the second
   menu row.
5. Enter the number from "Your details" under **Number of LEDs**.
6. **Do not change Data line (GPIO)!** A wrong value there leaves the lamp
   completely dark.
7. Tap **Save and restart**.

The lamp restarts and then blinks its password again. Your phone usually
reconnects to the lamp's Wi-Fi by itself; if not, pick it again as in step 3.

## Step 5: Enter your home Wi-Fi

1. Open **`http://192.168.4.1`** in the browser (as in step 4). The Wi-Fi
   settings appear. (If you are on another page, tap **Settings** at the top, then
   **Wi-Fi**.)
2. Fill in the form:

   | Field | What to enter |
   |-------|---------------|
   | **Wi-Fi (SSID)** | The name of your home Wi-Fi, spelled exactly as on the router (upper and lower case matter) |
   | **Wi-Fi password** | The password of your home Wi-Fi |
   | **open Wi-Fi (no password)** | Only tick this if your Wi-Fi really has no password. Otherwise leave it empty. |
   | **Hostname** | The name you will find the lamp by later. You can keep `led-signal-basis` or choose your own name (see below). |

**Choosing the hostname:** The hostname is the lamp's name in your Wi-Fi. You
use it to open the lamp in the browser later. If you have several lamps, each
needs its own name. The name must have:

- 1 to 32 characters
- only lower-case letters `a`–`z` (no accents or umlauts), digits `0`–`9` and
  the dash `-`
- no spaces, no dash at the start or end

Examples: `livingroom`, `lamp-kitchen`, `led-2`. Write the name down under
[Your details](#your-details).

3. Tap **Save and restart**.

The page says "Saved. The device is restarting …". The lamp now restarts. Its
Wi-Fi disappears, and your phone goes back to your home Wi-Fi by itself (or you
pick it again).

## Step 6: Did it work?

Watch the lamp for about 20 seconds:

| What the lamp shows | What it means |
|---------------------|---------------|
| All LEDs light up **green** for a moment, then the lamp **twinkles** in colors | ✅ Done! The lamp is on your Wi-Fi. |
| The lamp blinks **white and in colors** again (the password) | ❌ The connection did not work. See "If something goes wrong". |

From now on the lamp joins your Wi-Fi by itself every time it is switched on.

## Finding the lamp later

When your phone or laptop is on the same Wi-Fi as the lamp, open this in the
browser:

**`http://<hostname>.local`**

Replace `<hostname>` with the name from [Your details](#your-details).
Example: hostname `livingroom` → `http://livingroom.local`. If you did not
change the hostname, the address is `http://led-signal-basis.local`.

There you can, for example, set the lamp's colors. Under **Settings** →
**Wi-Fi** you can still change the hostname later, and under **Settings** →
**LED strip** the number of LEDs.

If that address does not work (this happens on some Android phones): look in
your router's list of devices for a device called **`<hostname>`**. It
shows its address, e.g. `192.168.178.42`. Type that into the browser with
`http://` in front.

## If something goes wrong

**After saving, the lamp blinks the password again.**
It could not join your Wi-Fi and has opened its own Wi-Fi again. Check:

- Is the Wi-Fi name spelled exactly right (upper/lower case, spaces, dashes)?
- Is the Wi-Fi password right? It must have 8 to 63 characters.
- Is it a **2.4 GHz Wi-Fi** (not the "5G" network)?
- Is the lamp close enough to the router?

Then join the lamp's Wi-Fi again as in **step 3** and enter your Wi-Fi again
as in **step 5**. The page already shows your saved
Wi-Fi; an empty password field means "keep the password", so if in doubt,
enter it again.

**The page says "Hostname: 1 to 32 characters …".**
The hostname contains a character that is not allowed (e.g. a space or an
umlaut). See "Choosing the hostname" in step 5.

**Some LEDs stay dark.**
The number of LEDs set is too small. Set the right number as in step 4; if the
lamp is already on your Wi-Fi, at `http://<hostname>.local` → **Settings** →
**LED strip**.

**I can't find the Wi-Fi `led_signal_basis-…`.**

- Is the lamp blinking white and in colors? If not, it may already be on a
  Wi-Fi (it just twinkles then).
- Wait about 20 seconds after switching it on and refresh the Wi-Fi list.
- Unplug the USB cable briefly and plug it back in.

**The page `http://192.168.4.1` does not load.**

- Are you still connected to the Wi-Fi `led_signal_basis-…`? Some phones
  quietly switch back to the home Wi-Fi.
- Switch mobile data off and try again.
- Type exactly `http://192.168.4.1`, not into the search engine.

**The password is not accepted.**

- Only the letters `r`, `g` and `b`, all **lower case**, no spaces, exactly
  16 letters.
- If in doubt, read it again: disconnect your device from the lamp's Wi-Fi,
  and the lamp starts blinking again.

**My home Wi-Fi has changed (new router, new password).**
Nothing to do: if the lamp can't find your Wi-Fi any more, it restarts after
about 2 minutes and opens its own Wi-Fi again. Then set it up again from
**step 2**; you can skip step 4.

**Good to know:** Anyone on the same Wi-Fi can open the lamp's page and change
the settings. There is no login.

## New versions

The latest version of this guide and new versions of the lamp's software are
available here:

**<https://github.com/Theannor/led_signal_basis/releases>**

You can see which version your lamp has on its page under **Status** (line
**Version**). Installing new software needs a computer with a USB cable and
some technical skill. How to do it is described here:

**<https://github.com/Theannor/led_signal_basis#install-a-release-on-the-esp32>**

If in doubt, ask the person you got the lamp from.
