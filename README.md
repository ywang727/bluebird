# Zephyr RTOS IoT Tracker & Telemetry System

A robust, low-power IoT asset tracking and telemetry firmware built on **Zephyr RTOS**. This project integrates multi-sensor data acquisition with precise GNSS (GPS) positioning, transmitting telemetry data over low-power wide-area networks (LPWAN) using **LTE-M** via the **Quectel BG95** cellular module.

## 🚀 Key Features

* **Zephyr RTOS Core**: Leveraging Zephyr's native multi-threading, unified device driver model, and advanced power management.
* **Cellular Connectivity**: Low-power wide-area network data transmission over LTE-M networks using the Quectel BG95.
* **Precise GNSS/GPS Tracking**: Real-time outdoor localization using the BG95's integrated GNSS engine.
* **Onboard Telemetry**: Dynamic environmental or motion sensing through standard I2C/SPI sensor drivers.
* **Secure Firmware Updates**: Integrated MCUboot bootloader support for secure over-the-air (FOTA) or local DFU updates.
* **Clangd Code Navigation**: Integrated `.clangd` config for flawless IDE code indexing and navigation under Zed or VS Code.

## 📂 Project Structure

```
bluebird/
├── boards/nordic/bluebird/  # Custom board definitions for Bluebird (nRF52840)
├── app/
│   ├── CMakeLists.txt        # Application build configurations
│   ├── prj.conf              # Application Kconfig options
│   ├── sysbuild.conf         # Sysbuild configuration (activates MCUboot)
│   ├── VERSION               # Single-source version file
│   ├── src/
│   │   ├── main.c            # Core application entry
│   │   └── shell/
│   │       └── fwinfo.c      # Custom 'fwinfo' shell command implementation
│   └── sysbuild/
│       └── mcuboot/          # MCUboot sub-image overlays and configurations
├── tasks.py                  # Invoke helper tasks for compilation, flashing, and DFU
└── .clangd                   # Clangd diagnostic configurations
```

## 🛠️ Getting Started

### Prerequisites

1. Set up the Zephyr SDK and Python virtual environment.
2. Initialize `west` workspace and update modules:
   ```bash
   west init -l .
   west update
   ```

### Daily Commands (via Invoke)

From the `app/` directory (inside your Python virtual environment), use the following shortcuts:

* **Build the project** (Pristine clean / Incremental):
  ```bash
  inv pris    # Full pristine clean build
  inv build   # Quick incremental build
  ```
* **Flash the firmware**:
  ```bash
  inv flash   # Erase & program MCUboot and the signed App
  ```

---

## 📲 DFU Firmware Upgrades (MCUmgr)

Our firmware supports Simple Management Protocol (SMP) over USB CDC ACM serial sharing the Shell terminal.

### 1. Setup Connection

Configure the serial connection profile (e.g., using `COM17`):
```bash
inv dfu-setup COM17
```

### 2. Check Firmware Status
```bash
inv dfu-list
```

### 3. Upload & Reset (Upgrade Flow)
1. Upload the signed binary:
   ```bash
   inv dfu-upload
   ```
2. Mark for test & reset (replace `<hash>` with the 64-character hash of slot1):
   ```bash
   inv dfu-test <hash>
   inv dfu-reset
   ```
3. Once booted into the new firmware, confirm the upgrade:
   ```bash
   inv dfu-confirm
   ```

---

## 📝 Version Management

We enforce single-source versioning. To release a new firmware version:
1. Open `app/VERSION` and modify the values (e.g. `VERSION_MAJOR`, `VERSION_MINOR`).
2. Recompile using `inv pris`.
3. The build system will automatically embed the version to:
   - The MCUboot signed image header (visible under `inv dfu-list`).
   - The C macro `APP_VERSION_STR` used in logs and the `fwinfo` shell command.
