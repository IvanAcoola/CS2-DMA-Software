# CS2 DMA Software

[![C++23](https://img.shields.io/badge/C%2B%2B-23-00599C?logo=c%2B%2B&logoColor=white)](https://en.cppreference.com/w/cpp/23)
[![Visual Studio 2026](https://img.shields.io/badge/Visual%20Studio-2026-5C2D91?logo=visualstudio&logoColor=white)](https://visualstudio.microsoft.com/)
[![Platform](https://img.shields.io/badge/platform-Windows-0078D4?logo=windows&logoColor=white)](https://www.microsoft.com/windows)
[![Build](https://img.shields.io/badge/build-Release%20x64-brightgreen)](#building-from-source)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

Open-source DMA software for CS2. Version 2.0 includes bug fixes, additional features, and support for multiple KmBox device types.

This README covers installation, building, configuration, and the included features. For questions, use the contacts at the end of this page.

## Contents

- [Installation](#installation)
- [Building from source](#building-from-source)
- [Configuration](#configuration)
- [Features](#features)
- [Screenshot](#screenshot)
- [FAQ](#faq)
- [Contacts](#contacts)
- [Credits](#credits)

## Installation

Download the executable from the project release or build it from source. Keep the executable and its required files together in the same directory:

| File or folder | Purpose |
| --- | --- |
| `offsets.json` | CS2 offsets data |
| `client_dll.json` | Client DLL schema data |
| `config` | Saved application configurations |
| `FTD3XX.dll` | FTDI device runtime |
| `leechcore.dll` | LeechCore runtime |
| `vmm.dll` | MemProcFS VMM runtime |

The JSON data files are available from [cs2-dumper](https://github.com/a2x/cs2-dumper/tree/main/output). Make sure the DLL files required by your DMA setup are also present beside the executable.

[Check the published executable on VirusTotal](https://www.virustotal.com/gui/file/27bb987a9db9f6abdd05cd4e7d164074e1d4985936a1960ee8b6bcbe10cb3382?nocache=1) (compare the file hash when verifying a download).

## Building from source

1. Clone the repository:

   ```bash
   git clone https://github.com/IvanAcoola/CS2-DMA-Software.git
   ```

2. Open `dma.slnx` in Visual Studio 2026.
3. Select the `Release | x64` configuration and build the solution.

The project is configured for C++17 and is ready to build with the listed configuration.

## Configuration

Create `config.json` beside the executable. Choose a device type and provide the fields required for that type.

**KmBox Net example**

```json
{
  "type": "net",
  "en": "en",
  "ip": "192.168.2.198",
  "port": 12345,
  "uuid": "0000000"
}
```

**KmBox BPro example**

```json
{
  "type": "b",
  "en": "en"
}
```

| Key | Values | Description |
| --- | --- | --- |
| `en` | `en`, `ch` | Interface language: English or Chinese |
| `type` | `net`, `net+`, `b`, `none` | Device type; `none` runs without a KmBox |
| `ip` | IP address | KmBox Net address; used with `net` or `net+` |
| `port` | Integer | KmBox Net port; used with `net` or `net+` |
| `uuid` | String | KmBox Net device UUID; used with `net` or `net+` |

## Features

- **Visuals:** boxes, health bars, weapon names, distance, player names, eye rays, bones, and lines to players
- **AimBot:** hotkey, FOV, visibility check, smoothing, ignore-on-shot, auto-shot, and per-weapon-type FOV, smoothing, and target-bone settings
- **Radar:** small and large sizes with automatic map selection
- **TriggerBot:** hotkey, always-on or hold-key mode, and delay
- **Utilities:** team check
- **Configurations:** create, save, load, and delete configuration files
- **Languages:** English and Chinese

## Screenshot

![Application screenshot](https://i.ibb.co/VWYVD6qn/Screenshot-1.png)

## FAQ

### How do I open or hide the menu?

Press `F8` on the main computer keyboard. Key bindings work on the main computer.

### `vmm.dll` not found

Check the installation files and make sure the required DLL files are in the same directory as the executable.

### How can I contact or support the author?

Use the Telegram link in the [Contacts](#contacts) section.

## Contacts

- [Telegram](https://t.me/cherepoveciv) — support in English, Russian, and Hebrew
- [GitHub](https://github.com/IvanAcoola)

## Credits

- [CS2_DMA_Extrnal](https://github.com/Mzzzj/CS2_DMA_Extrnal)
- [KmBoxNet](https://github.com/TKazer/KmBoxNetManager)
- [KmBoxB](https://github.com/sys-1337/kmbox-communication)

## License

This project is distributed under the MIT License. See [LICENSE](LICENSE) for details.
