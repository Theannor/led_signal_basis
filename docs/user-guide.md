# LED lamp: User guide

[Deutsche Version](anleitung.md)

Your LED lamp is above all a cosy Christmas light: at the press of a button it
glows in seven light modes, with no setup at all. **Part 1** shows how.

If you also want to control the lamp with a phone or laptop (choose colors,
switch light modes in the browser), connect it to your home Wi-Fi once.
**Part 2** explains this step by step. You need no technical knowledge for
either.

## Your details

| Detail | Value |
|:-------|-------|
| **Number of LEDs** (depends on the hardware you use) | ________ |
| **Hostname** (you choose it in step 5; unchanged: `led-signal-basis`) | ________ |

In this guide, **`<hostname>`** stands for the hostname you wrote down here.

## Part 1: Light modes with the button

### Switch on and start a light mode

1. Plug the USB cable into the lamp and into a USB power adapter
   (e.g. a phone charger).
2. The lamp starts in normal operation. If it is not set up on your Wi-Fi yet,
   it blinks white and in colors (that is its Wi-Fi password, see part 2);
   otherwise it twinkles in colors.
3. Press the button **once, briefly**. The lamp restarts and after about a
   second glows in the first light mode: **Candlelight**.

### Change the light mode

Every further short press switches to the next light mode. After the seventh,
the first one comes again.

| No. | Light mode | What it looks like |
|:----|:-----------|:-------------------|
| 1 | Candlelight | Warm white; every LED strand flickers on its own, and now and then one dips briefly, like a candle in a draft |
| 2 | Golden stars | Soft warm white; now and then a single LED flashes up in gold or white and slowly fades out |
| 3 | Colored string | Every LED strand in red, green, gold or blue; the strands get brighter and dimmer one after another, and the colors move around the tree |
| 4 | Red-gold-green | The whole tree changes color very slowly; the change moves from the bottom to the top |
| 5 | Snowfall | Faint, cool blue-white; in every LED strand a white flake falls from top to bottom now and then |
| 6 | Embers | Red and orange glowing irregularly, brightest at the bottom; now and then a strand flares up |
| 7 | Fireworks rocket | A yellow-orange rocket rises quickly in one LED strand, at the top everything lights up all around in a random color, then the color slowly falls down and gets darker; after a short pause the next one starts |

Except for the fireworks rocket, all light modes change slowly and gently; nothing blinks hectically.

### Switch off and back to normal operation

Hold the button for **3 seconds** until the LEDs go out: the lamp is off, even
with the USB cable plugged in. A **short** press switches it on again. It does
not remember the light mode: afterwards (as after unplugging the USB cable and
plugging it back in) it is in normal operation, and the next press starts with
Candlelight again.

### Good to know

- While a light mode started with the button is running, the lamp's Wi-Fi and
  Bluetooth are off. Its page in the browser cannot be reached then.
- The light modes are made for LEDs that hang on the tree in vertical strands,
  alternately from the bottom up and from the top down. If they hang
  differently, the snow, for example, does not fall downwards.

### Light modes in the browser

Once the lamp is set up on your Wi-Fi (part 2), you can also choose the light
modes in the browser. Wi-Fi and Bluetooth stay on.

1. Open `http://<hostname>.local` in the browser
   (see "Finding the lamp later" in part 2).
2. Tap **Light mode** in the menu at the top.
3. Tap a light mode. It shows on the lamp right away.
   **Signal** is normal operation: the lamp twinkles in its colors.

If someone chooses new colors (in the browser or via Bluetooth), the lamp
switches back to **Signal** by itself. After unplugging and plugging in,
**Signal** is active again, too.

## Part 2: Wi-Fi setup (optional)

You only need this part if you want to control the lamp with a phone or
laptop. The light modes with the button work without it.

### What you need

- the LED lamp with its USB cable and a USB power adapter (e.g. a phone charger)
- a smartphone, tablet or laptop with Wi-Fi
- the **name** of your home Wi-Fi and the **Wi-Fi password**
  (often printed on the back of your router)
- something to write with (paper and pen)

> **Important:** The lamp only works with a **2.4 GHz Wi-Fi**. Most routers
> offer one. If your router shows two networks (e.g. "MyWiFi" and "MyWiFi-5G"),
> use the one **without** "5G".

### Overview

1. Switch the lamp on: it opens a small Wi-Fi of its own.
2. Read the password of that Wi-Fi from the lamp: it is blinked in colors (step 2 explains exactly how).
3. Join the lamp's Wi-Fi with your phone or laptop.
4. Set the number of LEDs in the browser.
5. Enter your home Wi-Fi in the browser and choose a name for the lamp.
6. Done: the lamp joins your Wi-Fi and twinkles.

### Step 1: Switch the lamp on

Plug the USB cable into the lamp and into the power adapter.

The very first time, the lamp does not know your Wi-Fi yet. So it opens **its
own Wi-Fi** for you to set it up. You can tell because all LEDs **blink white
and in colors together**: the lamp is showing you its password.

### Step 2: Read the password from the lamp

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

### Step 3: Join the lamp's Wi-Fi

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

### Step 4: Set the number of LEDs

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

### Step 5: Enter your home Wi-Fi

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

### Step 6: Did it work?

Watch the lamp for about 20 seconds:

| What the lamp shows | What it means |
|---------------------|---------------|
| All LEDs light up **green** for a moment, then the lamp **twinkles** in colors | ✅ Done! The lamp is on your Wi-Fi. |
| The lamp blinks **white and in colors** again (the password) | ❌ The connection did not work. See "If something goes wrong". |

From now on the lamp joins your Wi-Fi by itself every time it is switched on.

### Finding the lamp later

When your phone or laptop is on the same Wi-Fi as the lamp, open this in the
browser:

**`http://<hostname>.local`**

Replace `<hostname>` with the name from [Your details](#your-details).
Example: hostname `livingroom` → `http://livingroom.local`. If you did not
change the hostname, the address is `http://led-signal-basis.local`.

There you can, for example, set the lamp's colors or choose a light mode
under **Light mode** (see part 1). Under **Settings** →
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

**The button does not react.**
Press it briefly but firmly. If that does not help, unplug the USB cable
briefly, plug it back in and try again.

**The lamp suddenly glows in a light mode and its page in the browser cannot be
reached.**
Someone pressed the button; in a light mode started with the button, Wi-Fi and
Bluetooth are off. Unplug the USB cable briefly and plug it back in.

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
