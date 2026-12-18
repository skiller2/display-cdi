---
title: Wireless devices
orden: '07'
---

# Wireless devices

The panel can work with wireless pushbuttons and detectors, grouped into zones.

## Wireless zones

Menu: **Settings → Wireless zones**

![Wireless zones](img/zonas-inalambricas.png)
<!-- CAPTURA: reemplazar img/zonas-inalambricas.png por foto real -->

| Field | Description |
|---|---|
| Enabled | Enables the zone |
| Zone name | Name shown in the events |
| Devices to trigger | How many devices of the zone must detect to trigger the alarm |
| Camera URL | Associated camera (optional) |

## Wireless devices

Menu: **Settings → Wireless devices**

The screen shows a table with all known devices: address (MAC), whether it is enabled, name, type and zone.

![Wireless device list](img/dispositivos.png)
<!-- CAPTURA: reemplazar img/dispositivos.png por foto real con dispositivos cargados -->

- **Refresh** requests the list from the panel again.
- **Touching a row** opens the device for editing.

### Pair a new device

1. Tap **Pair**. The panel spends **20 seconds** searching for devices (status *Pairing 20 s...*).
2. During that time, activate the new device according to its manual (for example, by pressing its pairing button).
3. The detected device appears in the table as **Unregistered**.
4. Tap its row, fill in the data and tap **Save** (see below).

### Edit or register a device

![Edit device](img/dispositivo-editar.png)
<!-- CAPTURA: reemplazar img/dispositivo-editar.png por foto real -->

| Field | Description |
|---|---|
| Enabled | If unchecked, the panel ignores the device |
| Device name | Descriptive name (*Lobby pushbutton*) |
| MAC | Address of the device (filled in by the panel) |
| Type | **Pushbutton** or **Detector** |
| Zone | Wireless zone it belongs to |

- **Save** saves only this device.
- **Delete** removes it: tap **Delete** and then **Confirm** (*Touch Confirm to delete*).
- **Cancel** closes without changes.
