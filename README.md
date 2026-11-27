<p align="center">
  <img src="https://img.shields.io/badge/WaestaClient-v1.0-blueviolet?style=for-the-badge&logo=gamepad&logoColor=white" alt="Version"/>
  <img src="https://img.shields.io/badge/DDNet-Cheat%20Client-ff6b6b?style=for-the-badge&logo=steam&logoColor=white" alt="DDNet"/>
  <img src="https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white" alt="Platform"/>
  <img src="https://img.shields.io/badge/Language-C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++"/>
  <img src="https://img.shields.io/badge/License-Open%20Source-success?style=for-the-badge&logo=opensourceinitiative&logoColor=white" alt="License"/>
</p>

<h1 align="center">
  🎮 WaestaClient
</h1>

<p align="center">
  <b>Advanced cheat client for DDNet — packed with Aimbot, Movement, Flight and Visual assists.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Aimbot-✔-brightgreen?style=flat-square" alt="Aimbot"/>
  <img src="https://img.shields.io/badge/Movement-✔-brightgreen?style=flat-square" alt="Movement"/>
  <img src="https://img.shields.io/badge/Flight-✔-brightgreen?style=flat-square" alt="Flight"/>
  <img src="https://img.shields.io/badge/Visuals-✔-brightgreen?style=flat-square" alt="Visuals"/>
  <img src="https://img.shields.io/badge/Anti%20Detect-✔-brightgreen?style=flat-square" alt="Anti Detect"/>
</p>

---

## 📋 Table of Contents

- [🎯 Features](#-features)
- [🔫 Aimbot System](#-aimbot-system)
- [🏃 Movement Assists](#-movement-assists)
- [🚀 Flight Assists](#-flight-assists)
- [👁️ Visual Helpers](#️-visual-helpers)
- [🛠️ Installation](#️-installation)
- [⚙️ Building](#️-building)
- [🤝 Contributing](#-contributing)

---

## 🎯 Features

WaestaClient offers **40+ features** that take your DDNet experience to the next level. All features are **OFF by default** — enable what you need from the settings menu.

### 🏗️ Architecture

```
WaestaClient
├── 🔫 Aimbot         → Targeting, auto fire, hook aimbot
├── 🏃 Movement       → Ice avoidance, balance, protection systems
├── 🚀 Flight         → Pilot, Hook/Fly Ride, Triple Fly
└── 👁️ Visuals        → ESP, range indicators, predicted path
```

---

## 🔫 Aimbot System

| Feature | Description | Modes |
|---------|-------------|-------|
| **Hook Aimbot** | Automatically aims hook at target | Closest / Lowest HP / Predicted |
| **Weapon Aimbot** | Automatically aims weapon at target | Closest / Lowest HP / Predicted |
| **Hidden Aim** | Your cursor stays still, targeting is server-side | — |
| **Auto Fire** | Automatically fires when target is in range | — |
| **Auto Hook** | Automatically hooks when target is in range | — |
| **Auto Hammer** | Automatic hammer swing | Closest / Frozen Priority |
| **Target Marker** | Red line + crosshair drawn to target | — |
| **Target Box** | Orange box around the target | — |
| **FOV Indicator** | Field of view lines displayed | — |

<details>
<summary>💡 <b>Aimbot Modes Detail</b></summary>

- **Mode 0 — Closest:** Targets the nearest player
- **Mode 1 — Lowest HP:** Targets the player with the lowest health
- **Mode 2 — Predicted:** Calculates the target's position 3 ticks ahead

</details>

---

## 🏃 Movement Assists

### Basic Movement

| Feature | Description |
|---------|-------------|
| **Auto Jump** | Automatically jumps while walking (3 modes) |
| **Moonwalk** | Rapidly alternates direction while holding a key |
| **Auto Hook** | Hooks to nearest surface when falling |
| **Auto Fire** | Continuous fire |
| **Fast Stop** | Instant stop (direction / direction+hook modes) |

### 🛡️ Protection Systems

| Feature | Description |
|---------|-------------|
| **Ice Avoidance** | Detects freeze tiles and reverses direction |
| **Throw Protection** | Prevents falling off edges |
| **Hook Hang** | Hang in the air using hook |
| **Hook Escape** | Releases hook when being pulled into freeze |
| **Jump Recovery** | Automatically jumps when falling into freeze |
| **Kill on Freeze** | Sends /kill when frozen |
| **Anti Fling** | Prevents being flung (stop / reverse modes) |
| **Jump Save** | Detects freeze/death and jumps to safety |
| **Hook Avoid** | Detects hook danger (cancel / redirect modes) |
| **Freeze Avoidance** | Advanced freeze prevention (reverse / jump / hook) |
| **Greedy Avoid** | Aggressive avoidance mode |
| **Anti AFK** | Prevents AFK kick |

### 🎭 Stealth Features

| Feature | Description |
|---------|-------------|
| **Fake Aim** | Fake crosshair (spin / random / reverse / nearest / fixed) |
| **Ghost Move** | Hides direction, hook and jump inputs |
| **Edge Balance** | Balances on platform edges (direction / hook / both) |

---

## 🚀 Flight Assists

| Feature | Description | Modes |
|---------|-------------|-------|
| **Pilot** | Fly towards your cursor | Simple / Smooth / Aggressive |
| **Hook Ride** | Ride using hook | Upward / Directional |
| **Fly Ride** | Fly by hooking onto players | Closest / Cursor Direction |
| **Triple Fly** | Triple fly system | Auto / Manual |
| **Hook Hover** | Hover in the air | Ceiling / Nearest Surface |
| **Laser Unfreeze** | Unfreeze frozen players with laser | Closest / Most Frozen |
| **Laser Solve** | Laser angle solver | — |

---

## 👁️ Visual Helpers

### HUD & ESP

| Feature | Description |
|---------|-------------|
| **Module Panel** | HUD showing active features |
| **Remaining Jumps** | Shows remaining jump count |
| **Offscreen Arrows** | Arrows pointing to players off screen |
| **Trajectory ESP** | Predicts path of all players |

### Range Indicators

| Feature | Description |
|---------|-------------|
| **Hook Range Circle** | Displays hook range |
| **Hammer Area** | Displays hammer hit zone |
| **Hammer FOV** | Displays hammer field of view |
| **Weapon Aim Line** | Line in weapon direction |
| **Enemy Jumps** | Shows remaining jumps of enemies |

### Map & Effects

| Feature | Description |
|---------|-------------|
| **Tile Outlines** | Freeze/Death tile outlines |
| **Predicted Path** | Predicts your own trajectory |
| **Rainbow Tee** | Rainbow color effect |
| **Trail** | Leaves a trail behind you |

---

## 🛠️ Installation

### Pre-built Release (Easy Way)

1. Download the latest release from the **Releases** page
2. Extract the folder wherever you want
3. Run `DDNet.exe`
4. Go to Settings → WaestaClient to enable features

### ⚠️ Important Notes

- All features are **OFF** by default
- Settings are saved to `%APPDATA%\DDNet\settings_waesta.cfg`
- The `data/waestaclient/` folder must be in the same directory as the exe

---

## ⚙️ Building

### Requirements

- **Windows 10/11**
- **Visual Studio 2022+** (with C++ support)
- **CMake 3.20+**
- **Git**

### Steps

```powershell
# 1. Clone the repository
git clone https://github.com/WaestaCode/WaestaClient.git
cd WaestaClient

# 2. Create build directory
mkdir build
cd build

# 3. Configure with CMake
cmake .. -G "Visual Studio 17 2022" -A x64

# 4. Build
cmake --build . --config Release --target game-client

# 5. Run
.\Release\DDNet.exe
```

---

## 🎮 Usage

### Settings Menu

Access WaestaClient settings via:

```
Settings → WaestaClient (from the sidebar)
```

There are 4 main tabs:

| Tab | Contents |
|-----|----------|
| 🔫 **Aimbot** | Targeting, auto fire/hook, auto hammer |
| 🏃 **Movement** | Jumping, protection, avoidance, balance |
| 🚀 **Flight** | Pilot, hook/fly ride, triple fly, laser |
| 👁️ **Visual** | ESP, range indicators, predictions, effects |

### Quick Start

1. Enable **Movement Assists** → Turn on
2. Enable **Ice Avoidance** → Automatically avoids freeze tiles
3. Enable **Hook Range Circle** → Visually shows hook range
4. Enable any other features you want

---

## 📂 Project Structure

```
WaestaClient/
├── src/
│   ├── game/client/components/tclient/
│   │   ├── waesta.cpp          # Main cheat engine (~1800+ lines)
│   │   ├── waesta.h            # WaestaClient class definition
│   │   ├── menus_waesta.cpp    # Settings menu UI
│   │   └── menus_tclient.cpp   # WaestaClient sidebar
│   └── engine/shared/
│       └── config_variables_waesta.h  # All config variables
├── data/waestaclient/          # Logo, fonts, language files
├── build/                      # Build output
└── README.md
```

---

## 🔧 Config Variables

All config variables start with the `wc_` prefix. They can also be changed via console:

```
wc_aimbot_enabled 1
wc_movement_enabled 1
wc_ice_avoid 1
wc_aimbot_fov 180
```

<details>
<summary>📋 <b>Full Config Variables List</b></summary>

#### Aimbot
| Variable | Default | Range | Description |
|----------|---------|-------|-------------|
| `wc_aimbot_enabled` | 0 | 0-1 | Main aimbot toggle |
| `wc_aimbot_hook` | 0 | 0-1 | Hook aimbot |
| `wc_aimbot_weapon` | 0 | 0-1 | Weapon aimbot |
| `wc_aimbot_mode` | 0 | 0-2 | Mode selection |
| `wc_aimbot_fov` | 90 | 1-360 | Field of view |
| `wc_aimbot_range` | 800 | 100-10000 | Range |

#### Movement
| Variable | Default | Description |
|----------|---------|-------------|
| `wc_movement_enabled` | 0 | Main movement toggle |
| `wc_ice_avoid` | 0 | Ice avoidance |
| `wc_fast_stop` | 0 | Fast stop |
| `wc_balance` | 0 | Edge balance |
| `wc_hook_avoid` | 0 | Hook danger prevention |

#### Flight
| Variable | Default | Description |
|----------|---------|-------------|
| `wc_flight_enabled` | 0 | Main flight toggle |
| `wc_pilot` | 0 | Pilot mode |
| `wc_hook_ride` | 0 | Hook ride |
| `wc_fly_ride` | 0 | Fly ride |
| `wc_triple_fly` | 0 | Triple fly |

</details>

---

## 🤝 Contributing

Contributions are welcome! To add a new feature or fix a bug:

1. **Fork** this repository
2. Create a new **branch** (`git checkout -b new-feature`)
3. **Commit** your changes (`git commit -m 'Add new feature'`)
4. **Push** your branch (`git push origin new-feature`)
5. Open a **Pull Request**

---

## ⚠️ Disclaimer

This project is for educational purposes only. The user is responsible for any consequences arising from its use. Using cheats may violate server rules and result in a ban.

---

<p align="center">
  <b>Take your DDNet experience to the next level with WaestaClient!</b> 🚀
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Made%20with-❤️-red?style=for-the-badge" alt="Made with love"/>
  <img src="https://img.shields.io/badge/By-WaestaCode-blueviolet?style=for-the-badge" alt="WaestaCode"/>
</p>
