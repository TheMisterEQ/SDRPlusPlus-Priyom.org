# Priyom for SDR++ — V2.5.5

**Live numbers-station schedules, one-click tuning, UTC countdowns and automatic frequency switching — directly inside SDR++.**

Priyom is an unofficial plugin for [SDR++](https://github.com/AlexandreRouma/SDRPlusPlus) that brings [Priyom.org](https://priyom.org/) transmission schedules into the receiver interface. Browse upcoming broadcasts, identify stations, tune a listed frequency with a click, and optionally arm individual transmissions for automatic tuning shortly before they begin.

> **Compatibility:** SDR++ 1.3.2 on Windows x64. Tested by compilation and binary import checks; verify runtime behavior with your own SDR++ build. SDR++ plugin compatibility can depend on the exact build.

## Features

- **Live schedule:** Retrieve upcoming numbers-station transmissions from the Priyom calendar, with manual refresh and a tooltip indicating the last successful update.
- **UTC and LOCAL clocks** Click either clock to switch the table and last refresh time. Hover over Schedule for a description of its link.
- **Filters** Use the funnel beside search to select a station, QTH and mode, enter lower and upper kHz limits and set a start time range (HH:MM). The range follows the selected clock and can cross midnight. Apply combines these filters with your search in both views. Clear resets the panel and keeps the search. Time expressions typed into search remain in UTC. Filters do not change auto-tuning.
- **Search and filtering:** Combine station ID, modulation, exact frequency or frequency range, Priyom QTH country and UTC start time (or time range) using commas in any order. Every condition must match (AND).
- **One-click tuning:** Click a frequency/mode entry to tune the currently selected SDR++ radio. Click a station name to open its Priyom page, or a UTC time to open that station's schedule.
- **Automatic tuning:** Tick **Auto** for individual transmissions. When the master **Auto** switch is enabled and the radio is ready, the plugin attempts tuning about 10 seconds before a selected transmission. The global switch does not erase individual selections.
- **QTH and flags:** Full country names and small graphical flags, sourced from Priyom.org where available. Missing or unknown country information is shown as `–` rather than guessed. **QTH indicates the country attributed to the station in Priyom; it does not necessarily identify the physical transmitter site.**
- **Two display modes:** An integrated SDR++ sidebar panel and an independently resizable floating schedule window. Press **P** to show or hide the floating window when SDR++ has keyboard focus and no text input is active.
- **Adjustable layout:** Drag the edges of all six columns to resize them. Resize the floating window freely; the table expands with the window. Adjustable opacity (20–100%).
- **Persistent settings:** A single editable `priyom.ini` file in the SDR++ application directory stores the floating window dimensions, column widths, opacity and automatic-tuning selections.
- **Efficient rendering:** Only visible schedule rows are rendered, helping keep the interface responsive.

## Search syntax

Type filters into the search field in the sidebar or floating window. Separate conditions with **commas**; their order does not matter. All conditions are combined using **AND**.

| Input | Matches |
|---|---|
| `M12` | Station name / identifier |
| `CW` | Modulation |
| `10446` or `10446kHz` | Frequency (a `kHz` suffix makes it an exact frequency match) |
| `3000-10000 kHz` | Inclusive frequency range in kHz |
| `Poland` | The country attributed to a station by Priyom.org, in English |
| `16:30` | Transmissions starting at 16:30 **UTC** |
| `16:30-17:00` | Transmissions starting between 16:30 and 17:00 **UTC**, inclusive |
| `M12, CW, 10446kHz, 16:30-17:00` | All four conditions must match; any order is valid |
| `M12, Poland, 16:30-17:00` | Station, QTH country and UTC time together |

Single hours and ranges are matched against the **transmission start time**, not the current clock or the remaining countdown. A time range that crosses midnight (for example `23:30-01:00`) is supported.

Country names come exclusively from Priyom's QTH metadata. If that information is unavailable, no country is invented; the matching table refreshes automatically when QTH information arrives. The single DLL supports English, Russian, Ukrainian, German, Spanish and Polish. The selected language determines localized QTH search and is saved in `priyom.ini`. Existing space-separated filtering remains available for simple station/mode/frequency searches.

## V2.5 interface and QTH

- One toolbar row: Refresh, Auto, UTC, LOCAL, language selector, Schedule, right-aligned opacity. Narrow sidebars can scroll the toolbar horizontally.
- Local time is read from Windows; the schedule and search times remain UTC.
- Windows UI language is the initial default (English fallback); one DLL switches languages at runtime. If the SDR++ font lacks Cyrillic or accented glyphs, readable ASCII transliteration is used instead.
- QTH parser handles case-insensitive IDs, repeated country markers, merged cells, operator mappings, explicit digital variants and missing station detail pages. Unknown or ambiguous data is not guessed.
- Cached station-country lookups and event filtering only when data, query, language or expiry changes.

## Interface

| Column | Function |
|---|---|
| Station | Station identifier and link to the Priyom station page |
| kHz / mode | Transmit frequency, modulation and click-to-tune |
| QTH | Country name and flag when available |
| UTC | Scheduled start time; click for the station schedule |
| Starts in | Live countdown until the broadcast |
| Auto | Arm or disarm automatic tuning for that entry |

The floating window minimum width is measured from the actual single-row toolbar, including translated controls and the opacity slider. Height is freely resizable subject to ImGui's native minimum. All six table columns share the viewport using relative stretch weights; Auto always ends the grid and the table never scrolls horizontally. Dragging a divider redistributes width with its adjacent column. Old pixel-width settings are reset once; the new ratios are stored in priyom.ini. Only a narrow sidebar toolbar may scroll horizontally.

## Installation

1. Close SDR++.
2. Back up any existing `modules/priyom.dll`.
3. Download the V2.5 ZIP and extract `priyom.dll` into the SDR++ `modules` directory, replacing the old version.
4. Start SDR++ and enable/open **Priyom** from the module interface if necessary.
5. The plugin automatically creates `priyom.ini` next to `sdrpp.exe` when settings are saved.

**Important:** The SDR++ application directory must be writable to save `priyom.ini`. For portable SDR++ installations, a folder in your user directory is usually easiest. Keep only one Priyom DLL in `modules` to prevent duplicate loading.

## Configuration

Configuration is stored in **`priyom.ini` next to `sdrpp.exe`**, not scattered across multiple user-profile files. It contains window and table preferences, opacity and automatic-tuning settings.

The plugin also stores individually armed transmissions under `[AutoTune]`. If no `priyom.ini` is present, V2.5 attempts to import previous settings once from `%LOCALAPPDATA%\SDRpp\Priyom\` and then uses the new file exclusively. For manual edits, close SDR++ first.

## Build from source

The release archive includes the Windows x64 DLL and the full plugin source. With Python 3 and LLVM (Clang and `lld-link`) available:

```powershell
python source/build.py
```

The resulting DLL is placed in `source/build_en/priyom.dll`. The source build depends on the SDR++ binary interface used by the supported build.

## Notes and limitations

- Priyom schedule information depends on third-party services. If a refresh fails, the plugin retains the last successfully downloaded schedule.
- QTH data is informational and may be incomplete. A country designation must not be taken as proof of transmitter location.
- Automatic tuning requires a ready SDR++ radio/source. It does not start a receiver that has not been configured.
- The plugin is **unofficial** and is not affiliated with Priyom.org or the SDR++ project.

## Credits

Schedule and station metadata: [Priyom.org](https://priyom.org/). SDR application: [SDR++](https://github.com/AlexandreRouma/SDRPlusPlus).