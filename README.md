# MetarMap2 Copilot

**MetarMap2 Copilot** is the touchscreen of [MetarMap2](https://github.com/dman776/metarmap2): firmware for a 2.8"
ESP32-S3 touch display that sits beside the Chart (the map on the wall) and works like a small version of MetarMap2
Cockpit (the Chart's `/cockpit` page). Pick the visualizer, see what the pixels mean, set the pixels' brightness, turn
auto-rotate on or off and choose which visualizers it skips, and find an airport's pixel or hear its weather.

The Chart stays in charge. The Copilot reads the Chart's state over its HTTP API and
sends it the same controls the Cockpit does; it never fetches weather or
drives pixels itself.

| Chart | Airports | An airport's card |
|---|---|---|
| ![The Chart panel: the visualizer, its steps, its legend, Auto and Pixels](docs/leds.png) | ![The Airports panel: a page of airports and the page strip](docs/airports.png) | ![An airport's card: its METAR, and Locate, AWOS and ATIS](docs/card.png) |
| **Brightness** | **Splash** | **Update** |
| ![The brightness sheet](docs/brightness.png) | ![The logo's splash: versions, addresses, Close and Firmware, the map picker's globe at the top left and the volume button at the top right](docs/splash.png) | ![The firmware update screen](docs/update.png) |
| **Visualizer picker** | | |
| ![The visualizer picker: a tile for each visualizer; Gusts, Wind Dir and TFR are skipped (dimmed, with a SKIP badge)](docs/picker.png) | ![The map picker: the maps announcing on the network, the one in use marked](docs/maps.png) | |

## What it does

Everything is a tap, with big targets and as little scrolling as possible. A rail down the left side has three
buttons: **Chart**, **Airports**, and the **logo**.

**Chart**

- The running visualizer, big, with ◀ and ▶ either side to step through them. It follows the Chart when something
  else changes the visualizer (auto-rotate, the web UI, Home Assistant). A name too long for the header shows its
  short name instead ("FC Forecast").
- Tap the visualizer for the **picker**: every visualizer at once, a tile each with its icon and short name
  ("Density Alt"), the running one lit; tap one to switch the Chart to it, or **Close**. Rainbow and Chase, which
  take the whole strip, have a purple border.
- **Press and hold** a tile (about half a second) to leave that visualizer out of auto-rotate, and hold it again to
  put it back, as on the Cockpit. A skipped visualizer's icon is dimmed, with a small **SKIP** badge; a tap still
  switches the Chart to it, and the hold doesn't. The mark and a pop (high to skip, low to put back; with **Sounds**
  on) are all a hold that works shows; a message at the bottom shows for a moment only when something's wrong.
  Rainbow and Chase are always left out ("Rainbow: always left out"), and the last visualizer still in rotation
  can't be skipped ("Can't skip the last one in rotation"). The skip list is the Chart's (Config > Visualizers), so
  a change made there or on the Cockpit shows here within a couple of seconds; the Copilot keeps none of it. Needs a
  Chart newer than 26.11.10; with an older one there are no marks, and a hold says "Update the Chart to skip
  visualizers". Hold several quickly and each keeps its mark until the Chart answers. If the Chart doesn't answer
  within 30 s (the Wi-Fi went), the mark is undone ("Couldn't change Wind"), and a hold still waiting to be sent
  after 20 s is dropped rather than done later. The messages show only while the picker is open.
- **Flight Category Forecast** and **Precipitation Forecast** step every airport through Now, +3h, +6h and +12h, so a
  row of four chips under the name shows which step the Chart is on, the current one lit. The row only appears for a visualizer that steps
  (needs a Chart newer than 26.11.08); with an older one it's left out.
- The chips are buttons, the forecast time picker: tap **+3h**, **+6h** or **+12h** and the Chart holds every pixel at
  that time instead of stepping (the Map page, the Cockpit and the Micro too). The held chip turns yellow with dark
  text, and the caption over the visualizer's name counts down to when the Chart steps by itself again ("BACK TO AUTO
  12:34"; how long is the Chart's **Hold a picked step**, 15 minutes to start with). Tap **Now** to let it step
  again, starting over at Now; tap the held chip again to start its time over. Auto-rotate waits while a step is held,
  and picking another visualizer lets go of it. A tap shows at once; if the Chart refuses it (the visualizer changed
  meanwhile) or doesn't answer, a message says "Couldn't pick +6h" and the chips show the Chart's step again. While
  the Chart is offline a held step shows as an ordinary lit chip, with no count. Holding a step needs a Chart with the
  time picker (newer than 26.11.26); with an older one the chips only show the step, and a tap says "Update the Chart
  to pick a time".
- The legend, showing only the entries the Chart is showing now: if every
  airport is VFR, just VFR (plus lightning or missing reports, if any). It
  appears once the Chart has switched, never unfiltered.
- Each entry's swatch looks like the Chart's pixels, as on the Chart's `/cockpit`
  page: a dot in its color, a bar for a range of colors, a ring for off, and
  blinking (a missing report's slow red blink), breathing (an estimated
  category, light precipitation), alternating between two colors (heavy
  precipitation), lightning's double flicker, or Chase's quick blink, at the
  Chart's speed for that entry (2 s when it gives none).
- An entry a row, its whole label (a long one wraps onto a second line). When
  they don't all fit, the list glides slowly down to the last entry, rests 2 s,
  glides back up, rests, and so on. Scroll it with a finger to read it your own
  way; 10 s after you let go it starts gliding again from there.
- Along the bottom: **Auto** (auto-rotate on or off, lit while on, counting down
  to the next visualizer) and **Pixels**, the brightness, which opens a sheet: a
  slider, - and + (5% a press), and 10%, 25%, 50% and 100%.

**Airports**

- A tile for every airport, with its flight category's color, in alphabetical
  order, twelve to a page. Swipe left or right for the next or previous page, or
  tap the strip under the tiles: a button for each page, named for its first
  airport (with more pages than fit, ◀ "3 / 9" ▶).
- A tap on an airport pulses its pixel white and opens its **card**: its code,
  flight category and name, its METAR, and three big buttons: **Locate** (pulse
  it again), **AWOS** (read its METAR aloud) and **ATIS** (its real ATIS, where it
  publishes one). While one plays its button is **Stop**. Closing the card (✕, or
  a tap beside it) stops it. For 2 s after a locate (opening the card, or
  **Locate**) the card says "Pixel pulsing on the Chart", while the pixel pulses.
- A tile also flashes, on its page, when the Chart pulses it from anywhere.
- While Rainbow or Chase runs, the tiles are dimmed and the card says locating
  is paused.

**The logo**

- Its dot is the Chart's connection: green, or red once the Chart counts as offline
  (and the screen dims): after 15 s of missed answers, not at the first one (see the splash, below). A yellow star on it: a firmware update.
- A tap shows the splash screen with the versions and the Chart's address, two
  buttons: **Close**, and **Firmware** (**Update v...** when there's one), the
  firmware update screen, a globe at the top left for the **map picker** (see
  **Several maps**) and a speaker button at the top right for the volume
  (see **Splash screen**). It closes on its own after 30 s.

**Status light**

- The board's RGB light on the back glows on the wall behind the Copilot, so you
  can tell its state from across the room:
  - **blue**, blinking while it joins the Wi-Fi, then steady if it can't (the
    splash says "Can't join" at the same moment);
  - **green** once it reaches the Chart, fading out after 10 s: dark while all
    is well;
  - **red** when the Chart stops answering (Wi-Fi still up), at the same moment
    the screen goes back to the splash (about 20-25 s; see the splash, below);
  - **purple**, breathing slowly, in Wi-Fi setup;
  - **yellow**, blinking, while a firmware update installs.
- Its brightness is on the web page's Settings (5% at first; 0 turns it off).

**Web page**

- The Copilot serves its own page at **http://metarmap-copilot.local/** (or its
  IP, which the logo's splash shows as "Settings: http://..."). Log in as
  **metar** with the password **map**, the same defaults as MetarMap2
  Web, and change the password on the page (or set `WEB_PASSWORD` in
  `secrets.h`). The page says so while it's still `map`.
- **Screen**: the Copilot's screen as a PNG, refreshed on demand or live (about
  once a second), and **Download PNG**.
- **Firmware**: the installed and available versions, the update channel and
  branch (or, on **Pick release**, the release), **Check now** and **Install**, with its progress.
- **Maps on the network**: the same list as the globe on the Copilot's splash (**Several maps**). **Find maps**
  scans the network once (about 3 s; "Scanning..." till it's in: nothing scans until you press it), then lists
  each Chart that announces itself: its name, its address (`host:port`, the port only when it isn't 80) and its
  version with its build, as on the screen (`v26.11.12`, or `v26.11.12+8 7df0437`), the one in use marked **In use**. Click another to switch to it at once, as a tap on the screen does: no
  Save, no restart; the Copilot shows its splash connecting to it, and the Chart address below shows it. Only a map
  the last scan found can be picked here; for any other Chart, type its address in **Settings**.
- **Settings**: the Wi-Fi network and password, and the Chart's address and port;
  saving restarts the Copilot with them. Leave the address (and port) empty to let the Copilot find the Chart
  itself after the restart (**First start**, under **Several maps**); an empty port is 80. A map picked on the Copilot's screen (**Several maps**) or in **Maps on the network** shows here as the
  Chart's address, with no restart. If it can't join the new network, use
  **Wi-Fi setup** on its screen (below). A USB build's `secrets.h` applies only
  when it changes, so what you save on the page stays.
  Also the **status light**'s brightness (0-100%, 0 for off), and **Sounds** (on at first): the chime and the
  pops (the picker's, the volume slider's), off for silence (the touch tick and the spoken weather stay). In the
  Chart's quiet hours they're silent anyway while the screen is dimmed, and the tick too; off stays off when it's
  awake. Both take effect at once and stay
  through restarts and firmware updates.
- **Remote control (for screenshots)** (off at first): lets a script with the page's login open the Copilot's
  screens and take screenshots over HTTP (see [Screenshots over HTTP](#screenshots-over-http)). It needs a web
  password of your own: while it's still `map` the checkbox won't turn on, and says to change the password first.
  It takes effect at once and stays through restarts; turn it off when you're done.
- **Log**: the last 32 KB of the Copilot's log (what the serial console shows,
  each line with the seconds since startup), following new lines as they come,
  and **Download**.
- The log starts with why the last run ended: `last run ended: task watchdog (reset reason 6)` (power-on,
  software restart, panic, task watchdog, brownout, ...). After a crash it also shows the crash, once (it's
  then cleared from flash, which adds a fraction of a second to that one startup): `last crash: task
  stream_net, PC 0x..., cause ..., ELF sha256 ...` and `last crash: backtrace 0x... 0x...` (up to 16 frames).
  A crash dump that can't be read is cleared too (`unreadable crash dump ..., erased`). The addresses can be
  given to `addr2line` with the `firmware.elf` of the same build: `xtensa-esp32s3-elf-addr2line -pfiaC -e
  .pio/build/es3c28p/firmware.elf 0x... 0x...` (the toolchain is in
  `~/.platformio/packages/toolchain-xtensa-esp32s3/bin`). That names the crashing code for a crash in our code;
  for a task watchdog it may not: the watchdog's interrupt aborts, so the PC and the first frames are the
  panic, abort and interrupt handlers, and the code that was spinning shows deeper in the backtrace, if it's
  within the 16 frames at all. A task watchdog reads `PC ..., cause 29, address 0x00000000` (abort's deliberate
  write to address 0) with `panic_abort`, `esp_system_abort`, `abort` and `task_wdt_isr` as the first frames.
- The dump stays in flash until a firmware that reads it starts, so it can be from **before an update** (a firmware
  without these `last crash` lines never cleared it): the line ends `(this firmware)` or `(an earlier firmware, not this
  one)`, by its ELF sha256. Decode an earlier one with that build's ELF: a release's or branch build's
  `metarmap_remote-es3c28p.bin` holds its ELF sha256 (the app description at offset 32: bytes 144-175), and a
  local build of the same commit (without a `secrets.h`, as CI builds) has the same addresses even though its own
  sha256 differs. After an update `last run ended` says `software restart`: the restart into the new firmware, not
  the crash.
- Also in the log, each with its time: settings written to flash (`settings: saved the volume (12 ms)`, only when
  a value changed), Wi-Fi (`wifi: got 192.168.x.x`, `wifi: disconnected (reason N)` once per reason in a row,
  `wifi: lost the IP address`), and the speaker (`stream: speaking KIAH's ATIS`, `stream: play; free internal heap
  ..., N older readers closing`, `stream: stop; free internal heap ...`). An older reader still closing holds its
  stack for a moment, so the heap at `play` is lower then than once it has gone.
- Live control of the Chart stays on the touchscreen, MetarMap2 Web and the Cockpit (remote control, below, is for
  screenshots).
- The page works through the Copilot's own endpoints (all behind the same login), listed in
  `src/remote_web.h`: `GET /api/state` (the versions, settings, `led`, `sounds`, `remoteControl` and the update's
  state: its `channel`, `branch` and `branches`, `release` and `releases` (the tags Pick release offers, newest
  first), `available` (newer: the star), `installable` (what **Install** can install) and `age` (`older`, `same` or
  `newer`, for Pick release)), and `POST /api/connection`, `/api/channel` (`channel=releases`, `latest`, `branch`
  with `branch=<name>`, or `release` with `release=v26.11.08`; the one not sent stays as it was), `/api/check`,
  `/api/install`, `/api/password`, `/api/led` (`brightness=0`-`100`), `/api/sounds` and `/api/remote-control` (each
  `on=1` or `0`). The map list: `GET /api/maps` (`scanning`, `done`, `error` such as `Not on Wi-Fi`, and `maps`:
  each `name`, `address`, `version` (as shown, with the build), `host`, `port`, `current`, `announced`), `POST /api/maps/scan` (starts a
  scan, answers at once) and `POST /api/maps/pick` (`host=` and `port=` of one of `maps`: 404 for a map the last
  scan didn't find; 409 while a scan runs, in Wi-Fi setup, or while a firmware update installs, whether it was
  started on the screen or with the page's **Install**). With remote control on, also `GET /api/ui/state` and
  `POST /api/ui/show`, `/api/ui/card` and `/api/ui/visualizer` ([Screenshots over HTTP](#screenshots-over-http)). Every `POST` needs the header
  `X-Copilot: 1`, and the address has to be the Copilot's IP or `metarmap-copilot.local`
  ([Network and security](#network-and-security)).

**Wi-Fi setup**

- A Copilot that isn't set up yet (the published firmware, or a build without
  `secrets.h`) opens its own open Wi-Fi network, **MetarMap2-Copilot-** and four
  letters from the board (e.g. `MetarMap2-Copilot-8160`), and shows how to join
  it: the name, and a QR code a phone's camera scans to join.
- On the phone, the setup page opens by itself (a captive portal, like a hotel's
  Wi-Fi), or go to **http://192.168.4.1/**. Pick your Wi-Fi from the networks
  the Copilot can see (2.4 GHz only), or **Other network...** for a hidden one,
  enter its password, and the Chart's address (`metarmap.local` unless you gave
  the Pi another hostname) and port, or leave them empty: the Copilot then looks for the Chart itself
  (**First start**, under **Several maps**). **Save and connect** restarts the Copilot
  on your Wi-Fi. No login here: it's your phone on the Copilot's own network.
- A Copilot that was set up but can't join its Wi-Fi any more (a new router, a
  changed password) shows **Wi-Fi setup** on its splash once it says "Can't
  join" or "Can't find". The same network and page come up; meanwhile, while no
  phone is joined, it keeps trying the saved Wi-Fi and closes Wi-Fi setup if
  that comes back (a router restarting). **Cancel**, or 10 minutes with no
  phone, also closes it.

**Splash screen**

- At startup: the MetarMap2 logo, the metarmap2 repo, the Copilot's firmware
  version and the Chart's (once it answers: v26.11.04, or v26.11.04+16 f86daa4
  when the Chart runs commits after a release), and
  "Connecting to Wi-Fi..." and "Connecting to the Chart..." turning OK, with the Chart's name on its own line
  under it (its map name, else its address, e.g. `metarmap.local`; shortened with dots only when it's wider than
  the screen, and accented letters without their accents, as the screen's font has none). Two
  seconds after both are OK, the Copilot fades in.
- If Wi-Fi hasn't joined after 15 s, it names the network: "Can't find
  *network*" (out of range, or 5 GHz only) or "Can't join *network*", and keeps
  trying. The Chart's line says "retrying" while the Chart doesn't answer.
- If the Chart stops answering, the Copilot goes back to it: "Reconnecting to the Chart... retrying" until the
  Chart answers, then the Copilot fades back in. Not while the update screen is open. A busy Chart (a Pi Zero W at
  full CPU) can miss an answer or two, so the Copilot only counts it as offline once `/api/live` has failed for
  15 s in a row, timed from the first failed poll; the splash comes 5 s after that. A Chart that stalls fails its
  first poll only when that poll times out (5 s), so it's offline about 20 s into the stall and the splash comes at
  about 25 s; a Chart that refuses the connection (its service stopped) fails at once: offline at 15 s, the splash
  at about 20 s. Till it's offline the screen keeps what it last showed, not dimmed (the auto-rotate countdown shows
  just "Auto"). An AWOS or ATIS tapped then still plays (with the ATIS's transcript). Other taps update the screen
  at once, but their command to the Chart is dropped, so the screen can snap back when the Chart answers again.
  Remote control (`/api/ui/card`, `/api/ui/visualizer`) answers 409, and icons wait. If Wi-Fi drops, the Copilot is offline as soon as the Wi-Fi
  stack reports it (when the access point just goes quiet, that takes a few seconds) and the splash comes 5 s
  later.
- A slow Chart (a Pi Zero busy sending an ATIS, say) is waited for without holding up the Copilot: each poll
  waits up to 5 s for it to answer and 5 s between parts of the answer, then counts as no answer. (Before, a
  Chart that stalled mid-answer could restart the Copilot.)
- The logo's splash (not the one at startup) has a speaker button at its top
  right: the speaker's volume. Its symbol shows the level, crossed out (muted) at
  0%. A tap opens a volume slider across the top of the screen, the same volume
  as the airport card's slider; letting go plays a short pop at the new level
  (none at 0%, with **Sounds** off, or while audio plays). A tap beside the
  slider, or 4 s without a touch, closes it; using it keeps the splash open
  another 30 s.
- A globe at its top left opens the **map picker** (below). The startup and reconnecting splash have it too, once
  the Copilot is on Wi-Fi, so a Chart that doesn't answer can be swapped for one that does.

**Several maps**

- With more than one Chart on the network, the Copilot can switch between them. Tap the logo, then the globe at
  the splash's top left: "Maps on the network" scans for about 3 s ("Scanning the network..."), then lists each
  Chart that announces itself, a row each: its name (the Chart's map name, or its Pi's hostname), its address (IP,
  with `:port` when it isn't 80) and its version: `v26.11.12+8 7df0437` for a Chart running 8 commits after its
  newest release tag (it announces its build then), else plain `v26.11.12`: on a release, and for any Chart that
  announces no build (an untagged version bump, a pre-release tag, no tag, a modified checkout, no git, or an
  older Chart). The Chart's own version line (its splash, the Copilot's for the Chart in use) can say more, such
  as ` modified` or the commit, than its row does. A long line ends in dots. The Chart in use is lit and says **In use**; it's always listed,
  even if it doesn't announce itself (named by its saved address, "not announced").
- Tap another row to switch to it at once, with no restart: the splash says "Connecting to the Chart..." with the
  Chart's name on the line under it until it answers, then the Copilot fades in with that Chart's visualizers,
  airports and spoken weather (the old Chart's are cleared at once, and anything still queued for it is dropped).
  The choice is saved as the Chart's address (the web page's Settings show it) and kept through restarts and
  firmware updates. The saved address is the Chart's own network name (`metarmap2-a1b2c3.local`), so it still
  works when the router gives the Pi a new IP; a Chart that announces no name is saved by its IP.
- Its IP is saved too, as a fallback: that network name only answers while the Chart's network discovery runs. If
  the name doesn't resolve 3 times in a row, the Copilot uses the saved IP (spoken weather too); it tries the name
  again every 5 minutes, and at once if the IP stops answering. Whenever the name answers at a new IP (the router
  moved the Pi), that IP is saved instead. This works for an address typed on the web page too, once it has
  answered.
- ⟳ scans again; ✕ (or a tap beside the list) closes it. The logo's splash stays open while the picker is, and
  30 s after it was last used. The Copilot only asks the network when the picker opens, on the web page's **Find
  maps** (**Web page**, above) and on a first start (below): nothing scans in the background.
- The web page's **Maps on the network** is the same list, from a browser: a pick there switches the Copilot the
  same way (it shows the connecting splash from whatever screen it was on, closing the update screen, an open card
  or sheet; not during Wi-Fi setup or while a firmware update installs, which the page then says). It counts as
  a choice, as a tap does: a first start's looking for a map (below) is over.
- **First start**: a Copilot that has no map picked or typed (a new one, with the setup page's Chart address left
  empty, or one whose address was emptied on the web page's Settings) looks for one itself, once it's on Wi-Fi:
  the same 3 s scan. Meanwhile it tries `metarmap.local`, the installer's usual hostname. Exactly one Chart found:
  it's used and saved, as if picked. Two or more: the map picker opens over the splash for you to tap one. None:
  it keeps the default address and scans again every 20 s while the Chart doesn't answer, 4 scans at most, and
  again at the next start. If the default address answers first, it's left as it is (and the Copilot looks again
  at the next start, until a map is picked or saved on the web page). A Copilot updated from an older firmware
  already has its map: it never looks, and its map never changes on its own. A map picked on the screen, an address saved
  on the web page's Settings, typed on the setup page (changed from the one shown) or in a USB build's
  `secrets.h` counts as chosen; an empty address never does.
- A Chart announces itself once it has network discovery (a MetarMap2 release with the map name setting, and the
  zeroconf package): if one is missing from the list, update it, then on its Home page tap **Install network
  discovery**. "No maps found" means none answered (the list then
  says so). Typing a Chart's address on the web page's (or the setup page's) **Chart address** still works for
  any Chart, announced or not.

**Firmware updates**

- The Copilot checks GitHub for new firmware at startup and every 6 hours. When
  there is some, a yellow star appears on the logo.
- The logo's splash screen has **Update v...** (or **Firmware**) for the update
  screen: the installed and available versions, the update channel, and
  **UPDATE**, which downloads the new firmware, checks it, installs it and
  restarts.
- The channels are metarmap2's: **Releases** (the newest release, if newer than
  the installed one), **Latest commit** (the newest commit of `main`) and
  **Branch** (the newest commit of the branch you pick), and **Pick release**:
  one release you choose, older ones too. The choice is saved.
- **Pick release** (on the screen and the web page) lists the 15 newest releases that have the firmware file
  (`metarmap_remote-es3c28p.bin`; not pre-releases or branch builds), newest first. Pick one: the screen says
  whether it's older, newer or the same as installed, and **INSTALL, KEEPING SETTINGS** (the page's
  **Install v...**) installs exactly that release, even an older one. The settings (Wi-Fi, the Chart's address,
  the web password, volume, status light, sounds, the update channel, the Chart's last quiet hours) are kept: they're in flash, outside the
  firmware, and every release reads them the same way. The star only shows for a newer release, so while the
  channel is Pick release the Copilot doesn't tell you about new releases: switch back to **Releases** for that.
- Firmware from a few commits after a release (`v26.11.10+3 abc1234`) counts as newer than that release, so
  Pick release can put it back to the release itself.
- **Going back to new firmware** after installing an older release: releases before Pick release don't have
  it, but every release (from the first, v26.11.05) has **Releases**, **Latest commit** and **Branch** on its
  update screen: from v26.11.08 the logo's splash, then **Firmware** or **Update v...**; in v26.11.05 to
  v26.11.07, keep holding a touch past the splash screen, to 10 s. An older release reads the saved Pick
  release as **Releases**, so it offers the newest release straight away: press **UPDATE**. Or pick
  **Latest commit** (the newest `main`) or a **Branch**. The web page's **Firmware** section came in
  v26.11.08: before that, use the screen. Back on firmware with Pick release, the channel is still Pick
  release (unless you chose another on the old one): choose **Releases** again to hear of new releases.
- What older releases lack: v26.11.05 to v26.11.07 have no web page, no Wi-Fi setup network, no ATIS and the
  first touch layout (the Info tab with ATIS, the side rail and the web page came in v26.11.08; ATIS reading
  along in the FAA's text only came in v26.11.10). They use the saved Wi-Fi as it is.

**Volume**

- While the speaker plays, the airport's card has a volume slider above its
  buttons: heard at once, and kept through restarts. It hides when the audio
  stops.
- Any time, the logo's splash has the same volume on its speaker button (top
  right): a tap opens a slider, heard at once and kept through restarts, with a
  short pop at the new level when you let go. Slide it to 0% to mute: the
  button shows a muted speaker. The two sliders follow each other. The volume
  is for everything the speaker plays: the spoken weather, the radio, the
  chime and the pops (not the touch tick).

**Spoken weather**

- **AWOS** on an airport's card reads its METAR through the speaker, as an AWOS
  reads it. It plays once, the card saying "Getting the
  AWOS..." and then "Playing the AWOS".
- AWOS and ATIS work only while the Chart can speak (`/api/live`'s `speech`); with
  speech off at the Chart, or no server set, they're dimmed. They follow the Chart
  within a couple of seconds of the switch.
- The words come from the Chart: metarmap2 newer than 26.11.07, with **Enable
  speech** on in its **Config > System > Spoken weather** and a speech server
  set there (Piper in Home Assistant, or Kokoro). The Copilot plays the Chart's
  `/api/speak/<code>.audio`, a WAV, as it is (no decoding), resampled to
  16 kHz. The Chart makes the clip before answering, so the first time can take
  a few seconds; it keeps it until the next METAR.
- If the Chart can't, the Copilot shows why, in the Chart's words (e.g. spoken
  weather is off, or the speech server can't be reached).
- A Chart that is slow to answer, or never does, ends in "no answer" on the card (after 2 minutes, or at once if
  it closes the connection) instead of restarting the Copilot. **Stop**, closing the card, or another AWOS or
  ATIS ends the wait at once.
- While it's being got or playing, the button that started it says **Stop** (with the stop symbol), and a press
  stops it. A press counts once: a second press of the same button within 0.7 s is taken for the same touch, so a
  finger the touch screen loses for a moment can't stop and start it again. If older requests to a slow Chart are
  still closing, a new one waits a moment for them (the card says to try again if they don't close).
- Always from the Copilot's Chart (`MAP_HOST`).

**Spoken ATIS**

- With **Spoken ATIS** on at the Chart (Config > System > Spoken weather), the
  card's **ATIS** reads an airport's ATIS aloud where it publishes a digital one
  (about 75 large US airports; dimmed for the others): the information letter,
  the runways and approaches in use, the NOTAMs.
- **Read along**: once the sound starts, the card's METAR gives way to the ATIS
  line by line in the FAA's text, with the line being said lit, the others
  dimmed, and it kept in view. The Chart sends the lines (`/api/atis/<code>/lines`); the
  Copilot knows how far into the audio it is from the WAV's length, so the
  highlight follows the voice closely. Tap the text to stop; after the end it
  stays to read, and a tap goes back to the METAR.
- The Chart makes the whole ATIS before answering, about half a minute on a
  Kokoro server, so "Getting the ATIS..." shows until it starts; the Copilot
  waits up to 2 minutes (then the card says "no answer"; Stop ends the wait). Once made, the Chart keeps it
  until the ATIS changes.
- Needs metarmap2 with spoken ATIS (after 26.11.07). How a word is said is set
  on MetarMap2 Web's Pronunciation page.

**Everywhere**

- A short tick from the speaker on each touch: one per touch (not again within 0.12 s), as the finger lands.
- A two-second airplane chime when it reaches the Chart (not again within a minute, so a flaky Wi-Fi doesn't
  ring on and on), and a short high pop when you hold a visualizer to leave it out of auto-rotate, a low pop when you
  hold it to put it back, and one when you let go of the splash's volume slider. They play at the speaker's volume
  (the slider), and not while the radio plays. **Sounds**
  on the web page's Settings turns them off (the tick and the spoken weather stay); a tick during one is mixed in.
  In the Chart's quiet hours the tick, the chime and the pops are silent while the screen is dimmed (see
  **Quiet hours** below).
- A touch has to move 16 px before it scrolls rather than taps, so a finger
  that drifts a little still taps.
- Like the Cockpit, a control you just touched keeps your setting for
  3 s while the Chart catches up.
- The visualizers' short names come from the Chart (metarmap2 after 26.11.08), and so do their icons: a Chart newer
  than 26.11.12 serves each one (`/api/icon/<name>`), and the Copilot fetches the ones it lacks and saves them, so a
  visualizer newer than the firmware (FAA Delays' hourglass) gets its icon too, and an icon the Chart changes follows
  it within a minute. The icons built into the firmware are the fallback: on a first start without the Chart, or
  with an older Chart. A visualizer whose icon the Copilot has from neither shows just its name. See
  [Visualizer icons](#visualizer-icons).

**Quiet hours**

- While the Chart's quiet hours are on (`/api/live`'s `quiet`), the screen's backlight dims to about 10%, so the
  Copilot doesn't light up a dark room. The screen still shows everything; it's only darker.
- A touch wakes it to full brightness. That first touch only wakes it: it presses nothing beneath it and makes no
  tick, so a tap on **Pixels** in the dark doesn't change anything until you can see what you're doing. Touch again
  to use it as usual (turn the pixels up, say): once you've lifted your finger, the next touch presses, even a
  quick second tap. A finger that slides or holds while waking it still presses nothing until you lift it.
- While it's dimmed it's silent too: no touch tick, no chime when it reaches the Chart, no pops (the picker's, the
  volume slider's), and one already playing stops. While a touch has it awake they play again (as **Sounds** on the
  web page allows), until it dims again. The spoken weather (METAR, ATIS, AWOS) and the radio still play: they only
  play when you start them.
- Only a touch wakes it. The web page's remote control (`/api/ui/...`) works on a dimmed screen but leaves it dim.
- 30 s after the last touch it dims again, for as long as quiet hours last. When they end it's at full brightness at
  once. Quiet hours starting while you're using it wait until it's been left alone for 30 s.
- While the Chart isn't answering, the Copilot keeps what it last said: a screen dimmed for quiet hours stays dim (a
  touch still wakes it). Switching to another Chart starts at full brightness until that one answers.
- It remembers what the Chart last said through a restart (saved in its settings when it changes), so a Copilot that
  restarts in quiet hours comes up dimmed and silent, not at full brightness. The Chart's first answer replaces it
  (full brightness at once if quiet hours have ended). If the Chart can't be reached after the restart, the screen
  stays dimmed until it can (a touch still wakes it). Wi-Fi setup and a first start (no Chart chosen yet) never come
  up dimmed or silent, and Wi-Fi setup forgets the remembered quiet hours. A factory image clears it with the other
  settings.
- The chime when it reaches the Chart follows the Chart's answer: if that answer says quiet hours and the screen
  is dimmed, there's no chime (after a power cut at night, say); if it says they're over, it chimes as usual.
- Needs a Chart whose `/api/live` says `quiet` (metarmap2 newer than 26.11.18); with an older one the screen never
  dims and the sounds are never muted. Quiet hours are set on the Chart.

The Cockpit's Map tab (the live map needs a browser), the visualizer's
description and the Micro switch are left out.

## Hardware

An LCDwiki **ES3C28P** ([wiki](https://www.lcdwiki.com/2.8inch_ESP32-S3_Display)):

- ESP32-S3 (N16R8): 16 MB flash, 8 MB PSRAM, Wi-Fi (2.4 GHz only)
- 2.8" ILI9341V 320×240 LCD, used in landscape with the USB-C port on the right
- FT6336G capacitive touch
- ES8311 audio codec and FM8002E amplifier, for a small speaker (up to 2 W
  into 4 Ω, per the wiki) on the 2-pin 1.25 mm speaker socket. It's optional:
  without one the Copilot is just silent

Power it from USB-C. The pin map is in
[include/board_es3c28p.h](include/board_es3c28p.h).

### Bezel

A bezel you can print on your own 3D printer holds the screen in your Chart:
[bezel/Metarmap Remote es3c28p_bezel_and_frame.3mf](bezel/Metarmap%20Remote%20es3c28p_bezel_and_frame.3mf)
for the ES3C28P. It's a Bambu Studio / OrcaSlicer project with two parts, a
black bezel and a yellow logo, so it prints in two colors (or in one, if you
leave the logo out). The project is sliced for a Flashforge AD5X with 0.2 mm
layers, 4 walls and 15% infill; pick your own printer and filament in the
slicer and slice it again.

## Install

The quickest way, with only Python 3 and a USB-C data cable: plug the board in
and run [`install.py`](install.py) (download that one file, or use a clone):

```sh
python3 install.py              # the newest release
python3 install.py --latest     # the newest build of the main branch
```

It downloads the release's factory image, checks its checksum, and flashes it
with esptool (yours if it's installed, or one it sets up for itself and then
removes). If it can't reach the board it shows the BOOT + RESET steps and tries
again. The Copilot then starts in **Wi-Fi setup**: join the network it names from
your phone and pick your Wi-Fi (see *Wi-Fi setup*). Other options:
`--port PORT`, `--file FILE` (a factory.bin you built), `--yes`.

Releases from v26.11.08 on have a factory image; `install.py` skips older ones.

To change the code, or build it yourself, use Setup below.

## Setup

You need [PlatformIO](https://platformio.org/) (the VS Code extension or
`pip install platformio`) and a MetarMap2 Chart on your network.

1. Optional: copy `include/secrets.example.h` to `include/secrets.h` and fill
   it in: your Wi-Fi network and password, and the Chart's address and port
   (`metarmap.local` or its IP; port `80` unless you changed
   `web_server.port`). `secrets.h` is git-ignored. The Copilot saves these in
   its flash the first time it starts with them, so they stay through firmware
   updates, which don't have them. Without `secrets.h`, the Copilot starts in
   **Wi-Fi setup** (above) and you set it up from your phone.
2. Connect the board by USB-C. It shows up as a serial port
   (`/dev/cu.usbmodem*` on macOS); no driver is needed.
3. Build and flash:

   ```sh
   pio run -t upload
   pio device monitor        # optional: the serial console
   ```

If the upload can't find the board, hold **BOOT**, tap **RESET**, release
**BOOT**, and upload again.

### Flashing a factory image yourself

`install.py` does this for you. Each release (and each branch build) has
`metarmap_remote-es3c28p-factory.bin`: the whole flash in one file (the
bootloader, the partition table and the firmware, which `pio run` also writes
to `.pio/build/es3c28p/factory.bin`). With
[esptool](https://github.com/espressif/esptool) (`pip install esptool`):

```sh
esptool --chip esp32s3 write-flash 0x0 metarmap_remote-es3c28p-factory.bin
```

(esptool before 5 spells it `esptool.py ... write_flash`.)

It also clears the board's saved settings, so the Copilot starts in **Wi-Fi
setup** and you set it up from your phone. To update a board that's already
set up, use its update screen (or `pio run -t upload`), which keeps them.

**A `factory.bin` you build yourself contains your `include/secrets.h`**: your
Wi-Fi password, the Chart's address and `WEB_PASSWORD`, if you set them. A board
flashed with it joins your Wi-Fi at once instead of starting in Wi-Fi setup, and
the file mustn't be shared. The ones attached to the GitHub releases are built
by GitHub without a `secrets.h`. To build one without yours, move
`include/secrets.h` aside first.

## Network and security

To find Charts for the map picker the Copilot asks the local network (mDNS/DNS-SD, `_metarmap2._tcp`), only
while the picker opens (or on the web page's **Find maps**, or a first start). A pick on the web page is refused
unless the last scan found that map, so a request can't point the Copilot at an address of its choosing that way
(the Settings form's Chart address, behind the same login and `X-Copilot` header, still can). A Chart announces
just its name, address, port, version and `/api/status`: no login.

The Copilot only uses the Chart's endpoints that need no login: `/api/live`,
`/api/status`, `/visualizer/...`, `/brightness/...`, `/locate/...`, and
`/api/speak/...` and `/api/atis/...` for the spoken weather, and `POST /api/forecast-step` for the step chips. It doesn't know
the Chart's username and password and can't change its saved configuration,
except the two auto-rotate settings those endpoints save: whether it's on
(`/visualizer/auto_rotate/on`, `/off`) and which visualizers it skips
(`/visualizer/<id>/skip`, `/unskip`).

Keep the Chart and the Copilot on a trusted local network, and don't expose the
Chart's web server to the internet. The Wi-Fi password is stored in the board's
flash, so treat the board like any device that knows it.

Firmware updates come only from this repo's GitHub releases, over HTTPS: the
Copilot trusts just the root certificates GitHub's API and downloads use
(`src/github_roots.h`), and checks each download against the SHA-256 GitHub
gives for it before switching to it. The published firmware has no Wi-Fi
settings in it.

The Copilot's own web page and its endpoints are behind its login (user `metar`; change the password from `map`).
With **Remote control (for screenshots)** on, anyone with that login can also open its screens, switch the Chart's
visualizer, pulse an airport's pixel and play its spoken weather; it's off until you turn it on.

Other web pages open in your browser can't use that login (`src/web_guard.h`). Every `POST` to the Copilot needs
the header `X-Copilot: 1`, which its own page and `tools/shoot.py` send and a page from another site can't (the
Copilot never answers the CORS preflight that would allow it); without it the answer is 403. Everything behind the
login also needs the address in the request to be the Copilot's: an IP address, or `metarmap-copilot.local` (or
`metarmap-copilot`). Any other name gets 403, so a page that points its own name at the Copilot (DNS rebinding)
gets nowhere; use the IP if your router gives the Copilot another name. And remote control can't be turned on, or
used, while the password is still `map`, which anyone could guess: change the password on the web page first (a
Copilot that had remote control on before keeps the setting, but its controls answer 403 until you do).

The Wi-Fi setup network is open and its page has no login, as anyone setting it
up has to be at the Copilot: it comes up only on a Copilot that isn't set up yet,
or from a tap on the Copilot's own screen, and closes after 10 minutes with
nobody joined. Its page's `POST`s send `X-Copilot: 1` too. Its address isn't checked: the setup network answers
every name with the Copilot (that's how a phone finds the page), and anyone on it can reach the page anyway.

## How it works

A background task on the ESP32's second core polls `/api/live` every 1.5 s
and `/api/status` every minute, and again whenever the visualizer changes (for
its legend), the same split the `/cockpit` page uses. The touch screen runs on
the other core, so a slow answer never freezes it. Controls are queued to the
background task and the next `/api/live` shows their result. A skip from the
picker is marked at once; the Chart's answer (`{"id", "skipped", "skip"}`, or a
400 with a `reason`) then sets the marks (and, for a 400 or a failure, the
message; a skip that worked has none), and after that
`/api/live`'s `visualizer.autoRotate.skip` keeps them up to date. Each skip
command has a number its answer carries back, so an answer ends its own hold
and the marks of holds still waiting stay on top of the Chart's list
(`src/skips.cpp`, unit tested). A skip still queued after 20 s (a Wi-Fi outage)
is answered as failed instead of sent.

A tap on a step chip is a `POST /api/forecast-step` with `{"index": n}` (`Content-Type: application/json`; 0 is Now),
queued the same way and numbered like a skip. The tapped chip shows at once and stays so until the Chart has answered
and a poll from after the answer has come; then `/api/live`'s `visualizer.step` (`pinned`, `pinnedIndex`,
`pinSecondsLeft`) is the truth again. A refusal (`400` `invalid`, `409` `no_steps`), no answer within 30 s, or a tap
still queued after 20 s puts the chips back to the Chart's step with a message (`src/step_pick.h`, unit tested). The
countdown is worked out from the last poll's `pinSecondsLeft` and when it arrived, on the screen's quarter-second
tick.

Firmware updates use the board's two firmware slots: the new firmware goes
into the spare one while the running one carries on, and the board switches
only after the whole file has arrived and matched its checksum. A failed or
interrupted download leaves the running firmware as it was. (The board's
bootloader can't roll back on its own, so if new firmware didn't start at all,
flash it by USB.) Installing an older release works the same way: nothing on
the board refuses older firmware (no anti-rollback or secure boot), and the
settings in flash stay as they are.

### Visualizer icons

Each visualizer's icon is a 20x20 alpha mask (A8: 400 bytes, 0 clear to 255 solid) that the screen draws in the
tile's text color, so it lights up with the tile and dims when skipped. The Chart serves its masks
(`GET /api/icon/<name>`, public, no login), and `/api/status` says which mask each visualizer's icon is
(`visualizers[].iconRev`, 8 hex digits that change when the mask does).

- After each `/api/status` the Copilot works out the icons it lacks: one with nothing saved, or saved at another
  `iconRev` than the Chart's (an icon built in at the Chart's `iconRev` counts as had). It asks for **one at a time**
  on the background task, the next only after the last one's answer, and nothing while the Chart is offline, so it
  never holds up the buttons or the polls. When one comes its tile changes in place (no rebuild).
- A fetched icon is saved in flash (`/ic/<name>.bin` on LittleFS: a 10-byte header with the `iconRev`, then the
  mask), written to a `.tmp` file and renamed, so a power cut leaves the old file or none. At startup the saved ones
  are loaded and a corrupt one is deleted (and fetched again).
- Which icon a tile shows: a saved one at the Chart's `iconRev` (or any saved one, from a Chart that doesn't say),
  else the one built in, else an older saved one, else none (just the name).
- Failures: a 404 waits 10 minutes before that icon is asked for again; a timeout, or an answer that's cut short or
  isn't exactly 400 bytes, 1 minute (nothing is saved). The Chart not answering at all isn't held against the icon.
  An older Chart (no `iconRev`) is asked once, for an icon the Copilot has neither saved nor built in; its 404 means
  it has no `/api/icon`, and it isn't asked again. Switching to another Chart forgets all that (the saved icons stay).
- The flash they're saved in is the `spiffs` partition of the 16 MB layout (3.4 MB, nothing else uses it), formatted
  as LittleFS on the first start of this firmware. If it can't be mounted, or is full, a fetched icon is kept in RAM
  only, till a restart. Firmware updates (over the air, or a factory image) don't touch it; erasing the flash
  (`pio run -t erase`, or `esptool erase-flash`) clears the saved icons, and they're fetched again.
- The built-in icons (`src/icons.c`) are the Chart's own masks, so they look the same (Rainbow is three plain arcs in
  one color). See [Generated files](#generated-files).

Which legend entries are in use comes from the Chart: `/api/live`'s
`visualizer.legendInUse` names them by the `key` each entry has in
`/api/status`. The Chart knows exactly what each pixel shows (an estimated MVFR is
MVFR and Estimated; light snow is Snow and Light). The Copilot always filters,
whatever the Chart's own "Only show legend items in use" setting is.

A Chart from before `legendInUse` doesn't say, so the Copilot works it out from
each pixel's current look in `/api/live`: its effect and color (so blinking red
isn't solid red), a color along a gradient entry (temperature, pressure), the
lightning flag for the flash entry, else the nearest entry with the same
effect.

The map picker asks the network for `_metarmap2._tcp` once when it opens (or ⟳), on its own short-lived task (ESP-IDF's
`mdns_query_ptr()`, 3 s, up to 20 answers), keeps one row per Chart (its IPv4 and IPv6 answers merged; an answer
without an address is looked up by its host name; its TXT record's `version`, and `commit` and `ahead` from a Chart
that announces its build, make the shown version, `map_list::versionText()`, which ignores a commit that isn't hex
or an `ahead` that isn't a number) and at most 8, sorted by name, the one in use always kept
(`src/map_list.cpp`, unit tested). Picking one saves it and hands it to the polling task (`MapClient::setMap()`): it
finishes the request under way, drops that answer (the old Chart's), and polls the new Chart from then on, its
`/api/status` first; the spoken weather's address changes with it, the old Chart's state is cleared, and commands
still queued for it are dropped. Nothing restarts. Each request looks the Chart's name up first; after 3 failed
lookups in a row it goes to the saved IP instead, until that stops answering or 5 minutes pass (`src/map_route.cpp`,
unit tested). On a first start, `map_list::autoPick()` (unit tested) decides from a scan's answers: use the one
Chart, open the picker, scan again, or leave it.

The web page's map list uses the same scan and rows. `POST /api/maps/scan` starts the scan and answers at once (the
scan runs on its task: the web server and Wi-Fi setup aren't held up), and the page polls `GET /api/maps`. A pick
(`POST /api/maps/pick`) is checked against the last scan's rows (`map_list::findPick()`, unit tested) and then
switches as a tap on the screen does (`ui_switch_map()`): the web server answers on `loop()`'s task, the one LVGL
runs on, so the switch runs there directly, as remote control's requests do; nothing is handed between tasks.

See the [MetarMap2 API documentation](https://github.com/dman776/metarmap2/blob/master/API.md)
for the endpoints.

| File | What it does |
|---|---|
| `src/main.cpp` | Setup, Wi-Fi, the main loop, serial commands |
| `src/remote_web.cpp`, `src/remote_web_page.h` | The Copilot's own web page: settings, firmware, the maps on the network, the log, screenshots |
| `src/log.cpp`, `src/log_ring.cpp` | Logging to serial and the last 32 KB kept for the web page |
| `src/png.cpp` | Screenshots as PNG (compressed by the ESP32-S3 ROM's deflate on the board) |
| `src/wifi_setup.cpp`, `src/remote_setup_page.h` | Wi-Fi setup: the Copilot's own network, the captive portal, the setup page |
| `src/wifi_setup_text.cpp` | Wi-Fi setup's network name, QR code text and network list |
| `src/ui.cpp` | The screens (LVGL), and remote control's actions on them |
| `src/ui_control.cpp` | Remote control's requests: the screen and button names, which airport or visualizer, `/api/ui/state` |
| `src/status_led.cpp` | The status light on the back: its color for what the Copilot is doing |
| `src/timing.h` | Timings the screens and the status light share |
| `src/map_client.cpp` | Polling the Chart and sending controls, on its own task |
| `src/map_parse.cpp` | The API's JSON into `MapLive` and `MapStatus` |
| `src/map_scan.cpp` | The map picker's scan: the Charts on the network (mDNS), on its own task |
| `src/map_list.cpp` | The map picker's rows: one per Chart, sorted, the one in use marked, the address to save; the splash's map name; a first start's pick; the web page's pick check |
| `src/map_route.cpp` | Reaching the Chart by its name, or by its saved IP while the name doesn't resolve |
| `src/legend.cpp` | Which legend entries the Chart is showing, and how a swatch looks at each moment (blink, pulse, flash...) |
| `src/pages.cpp` | The Airports panel's pages: alphabetical order, the page strip |
| `src/skips.cpp` | The picker's skip marks: holds waiting for the Chart's answer, and what to say |
| `src/step_pick.h` | The step chips' taps: what they show till the Chart has them, what to say, the held step's countdown |
| `src/icon_store.cpp` | Visualizer icons from the Chart: the saved file's format, the backoff, which to fetch, one at a time (host tested) |
| `src/icon_store_fs.cpp` | Their files on LittleFS and the images LVGL draws them from |
| `src/map_state.h` | The Chart's state as the Copilot knows it |
| `src/lvgl_port.cpp` | Display and touch for LVGL, screenshots |
| `src/audio.cpp` | The codec, the touch tick, the short sounds and the I2S output |
| `src/debounce.h` | One action per press: the touch tick's and the card buttons' debounce |
| `src/sounds.c`, `src/sounds.h` | The sounds, generated from `assets/sounds/*.mp3` |
| `src/stream.cpp` | The speaker's player: the spoken weather from the Chart, on two tasks |
| `src/stream_dsp.cpp` | The player's ring buffer, resampler and URL parsing |
| `src/net_wait.cpp`, `src/net_client.h` | Waiting on the network in turns, so a slow server can't trip core 0's watchdog: HTTP lines, status codes, JSON bodies |
| `src/last_run.cpp` | At startup: why the last run ended, and a crash's summary from flash, into the log |
| `src/third_party/minimp3.h` | The MP3 decoder (public domain); one marked change: its scratch can live in PSRAM |
| `src/updater.cpp` | Checking GitHub and installing firmware, on its own task |
| `src/update_check.cpp` | GitHub's release JSON, versions, what's an update |
| `src/settings.cpp` | Wi-Fi, Chart (also the map picker's), update, status light, sounds and remote control settings, in flash |
| `src/display.h` | Display and touch driver settings (LovyanGFX) |
| `install.py` | The installer: downloads a release's factory image and flashes it (Python only) |
| `tools/test_install.py` | Its tests: `python3 -m unittest discover -s tools -p 'test_*.py'` |
| `tools/shoot.py` | Screenshots over HTTP: opens named screens and saves PNGs (Python only); tested by `tools/test_shoot.py` |
| `tools/factory.py` | After each build: `factory.bin`, the whole flash for a blank board |
| `src/logo.c`, `src/star_icon.c`, `src/icons.c` | Images, generated from `assets/*.svg`, `assets/icons/*.svg` and `assets/icon_masks.py` |
| `src/github_roots.h` | The certificates trusted for GitHub, generated |
| `include/lv_conf.h` | LVGL settings and fonts |

## Development

The firmware uses the Arduino framework with [LVGL](https://lvgl.io/) 9,
[LovyanGFX](https://github.com/lovyan03/LovyanGFX) and
[ArduinoJson](https://arduinojson.org/) 7.

### Tests and lint

The parsing, legend, paging, skip marks, visualizer icons, remote control's requests, update-check, network-wait, offline grace, quiet-hours dimming and muting, debounce and audio (buffer, resampler, URL) code is plain C++ with unit tests that
run on your computer (PlatformIO's Unity framework). The JSON fixtures in
`test/test_parse` are real, trimmed answers from a Chart.

```sh
pio test -e native         # unit tests
pio check                  # static analysis (cppcheck)
pre-commit install         # once: clang-format and ruff on every commit
pre-commit run -a          # or run them on everything now
```

C++ is formatted by clang-format (Google style, 120 columns) and the Python
tools by ruff. GitHub Actions runs all of these and builds the firmware on
every push and pull request.

### Version

The splash screen's version comes from `git describe` at build time
(`tools/version.py`). Releases are named like metarmap2's, by the date they're
made: `vYY.MM.DD` (`v26.11.07`), with `.1`, `.2`... for another release the same
day (`v26.11.07.1`).

| Build | Shows |
|---|---|
| At a release tag | `v26.11.05` |
| Commits after it | `v26.11.05+3 abc1234` |
| Before the first tag | `abc1234` |
| With uncommitted changes | `... modified` |

### Publishing firmware

`.github/workflows/publish.yml` builds the firmware for the update channels:

- Push a release tag named for today (`git tag v26.11.07 && git push origin v26.11.07`): it
  creates the GitHub release, if there isn't one, and attaches
  `metarmap_remote-es3c28p.bin` (the app, which the Copilot's updater installs)
  and `metarmap_remote-es3c28p-factory.bin` (the whole flash, for a blank
  board). That's the **Releases** channel, and the list **Pick release** offers. Every release so far has
  the app under this name; one without it isn't offered.
- Each push to a branch replaces a pre-release tagged `build-<branch>` with that
  commit's firmware: `build-main` is **Latest commit**, the others are
  **Branch**. Deleting a branch removes its build.

A push or pull request that changes only the README and `docs/` doesn't run the
checks or build firmware. Tag pushes always do.

### Screenshots over HTTP

The Copilot's screens can be opened over its web server, by name, so a script (or Claude) can take the README's
screenshots without touching it. It's off until you turn on **Remote control (for screenshots)** in the web page's
Settings; turn it off again when you're done. It needs a web password of your own first: change it from `map` on
the web page, or the checkbox won't turn on.

```sh
export COPILOT_PASSWORD=...   # the web page's password (user metar)
python3 tools/shoot.py metarmap-copilot.local splash picker card:KHOU airports:2
python3 tools/shoot.py metarmap-copilot.local --out docs chart@leds.png airports@airports.png \
    card:KHOU@card.png brightness@brightness.png splash@splash.png update@update.png picker@picker.png close
python3 tools/shoot.py metarmap-copilot.local --out docs --delay 4 maps@maps.png close
```

`tools/shoot.py` (Python 3, nothing to install) opens each item, then saves the screen as `<item>.png` (or the name
after `@`): a screen (`chart` (the Pixels panel), `airports`, `splash`, `update`, `picker`, `brightness`, `volume`
(the splash's volume slider), `maps` (the splash's map picker: it scans for 3 s, so add `--delay 4`), `close`), `airports:N` (page N), `card:KHOU`, `card:N` (the Nth airport on the page
shown), `card:P:N` (on page P), `button:locate|awos|atis|stop` (on the open card) and `visualizer:wind`. It doesn't
turn remote control on: with it off it says so and stops. Give it the Copilot's IP or `metarmap-copilot.local`; it
sends the `X-Copilot: 1` header the Copilot wants on each `POST`.

The endpoints (`src/remote_web.h`), all behind the web page's login. Parameters go as a form or in the URL; each
`POST` needs the header `X-Copilot: 1` (curl: `-H 'X-Copilot: 1'`):

| Endpoint | Parameters | Does |
|---|---|---|
| `GET /api/ui/state` | | What's on screen (answers with remote control off too) |
| `POST /api/ui/show` | `screen=chart\|airports\|splash\|update\|picker\|brightness\|volume\|maps\|close`, `page=N` (with `airports`) | Opens it, as its tap (`maps` starts a scan: its rows come about 3 s later); `close` closes the picker, sheets, card, splash and update screen, back to the panel |
| `POST /api/ui/card` | `airport=KHOU` or `position=N` (and `page=P`); `button=locate\|awos\|atis\|stop` | Opens the airport's card (as a tap on its tile, on its page), then presses the button; `button=` alone presses it on the open card (`stop` only that way: opening a card stops what it says) |
| `POST /api/ui/visualizer` | `id=wind` (an id, name or short name) | Switches the Chart to it, as its picker tile |
| `POST /api/remote-control` | `on=1\|0` | The setting, as the web page's checkbox |

```sh
C="curl -s -u metar:$COPILOT_PASSWORD -H 'X-Copilot: 1' http://metarmap-copilot.local"
$C/api/ui/state
$C/api/ui/show -d screen=airports -d page=2
$C/api/ui/card -d airport=KHOU
$C/api/ui/card -d position=3 -d page=1 -d button=atis
$C/api/ui/visualizer -d id=wind
$C/screen.png -o screen.png
```

A control answers once the screen has changed and settled (a screen's fade, the speaker's state: up to about a
second), with `/api/ui/state`'s JSON: `remoteControl`, `screen` (`main`, `splash`, `update`, `startup` while it
connects, `wifiSetup`), `panel` (`chart`, `airports`), `overlay` (`none`, `picker`, `brightness`, `card`, `volume`, `maps`),
`card` (its airport, or null), `playing` (`awos`, `atis` or null), `page` and `pages`, `pageAirports` (the page's
airports, position 1 first), `airports`, `visualizer` (the id) and `visualizers`, and `online` (which stays `true` through the grace before
the Chart counts as offline, while the controls that ask the Chart answer 409 "The Chart isn't answering."). So a `GET
/screen.png` straight after it shows the new screen. Otherwise:

- **401** without the login (user `metar`, the web page's password);
- **403** while remote control is off or the web password is still `map`, for a `POST` without `X-Copilot: 1`, and
  for an address that isn't the Copilot's IP or `metarmap-copilot.local`;
- **400** for a screen, button or parameter it doesn't know (the text says which there are);
- **404** for an airport or visualizer the Chart doesn't have;
- **409** when it doesn't apply now: a button with no card open (or one whose airport has gone from the Chart's
  list since it opened), a disabled button (Locate while Rainbow or Chase
  runs, AWOS or ATIS while the Chart's speech is off, ATIS for an airport without one, Stop with nothing being got or
  playing), a
  page or position past the end, the startup splash or Wi-Fi setup on screen, an update installing, (for a visualizer) the Chart not
  answering, or (for a visualizer, and a card other than `button=stop`) the grace before the Chart counts as
  offline while its `/api/live` polls fail.

These are real taps: a card (as a tap on its tile) and `button=locate` pulse the airport's pixel on the Chart,
`/api/ui/visualizer` switches what the Chart shows (as a tap on its picker tile does), and `button=awos`
and `button=atis` play on the Copilot's speaker (a second press, or `stop`, stops it, also while it's still being
got). Each request is one press: the touchscreen's 0.7 s debounce of the card's buttons doesn't apply, so a
`button=awos` right after another stops it; and there is no touch tick. Unlike taps, in the grace before the Chart
counts as offline (its `/api/live` polls failing) `/api/ui/card` (opening a card, `locate`, `awos`, `atis`) and
`/api/ui/visualizer` answer 409 while the same touches on the screen go ahead; once the Chart is offline, till the
splash comes, they answer 200 again (`/api/ui/visualizer` excepted: it answers 409 while the Chart is offline). The splash closes itself
after 30 s and its volume slider after 4 s, as when tapped, so shoot them straight away.

### Serial console and screenshots

At 115200 baud the console logs the version, the connection and each control
sent, and the update checks. It also takes one-letter commands: `1` and `2`
open the Chart and Airports panels, `3` shows the splash screen, `4` the
update screen, `5` the visualizer picker, `6` the brightness sheet, `7` the
card of the Airports page's first airport, `H` logs the free memory, `W` starts Wi-Fi setup, and `S` sends a screenshot, which
`tools/screenshot.py` saves as a PNG (it needs pyserial):

```sh
python3 tools/screenshot.py /dev/cu.usbmodem* screen.png      # as it is
python3 tools/screenshot.py /dev/cu.usbmodem* airports.png 2  # Airports first
```

### Generated files

- `src/logo.c` and `src/star_icon.c` come from `assets/logo.svg` (the Chart's
  header logo) and `assets/star.svg`, and `src/icons.c` and `src/icons.h` from
  `assets/icons/` (white, so the screens can color them) and `assets/icon_masks.py`:
  `python3 tools/make_images.py`, which needs `rsvg-convert` (`brew install librsvg`).
- The visualizers' icons come from the Chart (see [Visualizer icons](#visualizer-icons)): a new visualizer's
  icon needs nothing here. The ones built in, the fallback, are A8 masks from `assets/icon_masks.py`, a copy of
  metarmap2's `src/metarmap/web/icon_masks.py` (the masks the Chart serves, with their `iconRev`s). To change them,
  copy a newer one over it and run `make_images.py` again; `make_images.py`'s `COMPILED` lists which are built in
  (not the hourglass: it comes from the Chart). `tools/test_make_images.py` checks `src/icons.c` matches.
- `src/sounds.c` and `src/sounds.h` come from the MP3s in `assets/sounds/`
  (`airplane-chime`, `hi-pop`, `lo-pop`), as 16 kHz mono PCM:
  `python3 tools/make_sounds.py`, which needs `ffmpeg` (`brew install ffmpeg`).
- `src/github_roots.h` comes from Mozilla's root certificate list:
  `python3 tools/make_ca.py`. Run it again if update checks start failing with
  a certificate error.
