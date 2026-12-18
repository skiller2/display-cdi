---
title: 'Installation: lines, inputs and outputs'
orden: '05'
---

# Installation: lines, inputs and outputs

These screens define how the installation is built. They are normally configured once by the installer. First see [How the settings screens work](04-configuracion.md#how-the-settings-screens-work).

## General

Installation data. The screen is long: swipe down to see all fields.

![General settings](img/general.png)
<!-- CAPTURA: reemplazar img/general.png por foto real; agregar una segunda captura con la parte de abajo (notas e información) -->

| Field | Description |
|---|---|
| Installation name | Shown on the main screen when everything is normal |
| System manuals URL | Web address of the system manuals |
| Fire extinguishers, fire hoses and EFAISA checklist | Web address of the control checklist |
| Equipment location | Where the panel is installed |
| Cloud URL | Address of the cloud service |
| Filter lines | Enables the detection filter of the lines |
| Cut-off relay | Enables the cut-off relay |
| Date and time | Current date and time of the panel (read only) |
| System type | Number of lines and inputs the equipment has (read only) |
| Notes | Free text for the installation staff |

At the bottom, technical information of the panel is shown (memory and version).

## Detection lines

![Detection lines](img/lineas.png)
<!-- CAPTURA: reemplazar img/lineas.png por foto real -->

| Field | Description |
|---|---|
| Enable detection filter | Applies to **all** lines. An alarm or fault is confirmed only if it lasts 5 seconds. Avoids false alarms from brief noise |
| Enabled | If unchecked, the line is not monitored and does not appear on the main screen |
| Double sensing | Detection mode with two sensors |
| Line name | Name shown in the alert bars. Use clear names: *Warehouse*, *Upper floor* |
| Camera URL | Address of a camera associated with the line (optional) |

## Inputs

![Inputs](img/entradas.png)
<!-- CAPTURA: reemplazar img/entradas.png por foto real; mostrar la lista desplegable de tipos abierta -->

| Field | Description |
|---|---|
| Enabled | If unchecked, the input is ignored |
| Input name | Name shown in the alert bars |
| Input type | Function of the input: alarm, technical alarm, fault, manual release button, etc. |
| Zone | Zone it belongs to (depending on the type) |
| Camera URL | Associated camera (optional) |

## Output timers

Configures when and for how long each output relay is activated.

![Output timers](img/salidas.png)
<!-- CAPTURA: reemplazar img/salidas.png por foto real -->

| Field | Description |
|---|---|
| Enabled | Enables use of the output |
| Output name | Descriptive name (*Siren*, *Gas cut-off*) |
| Delay | Wait time before activating the relay |
| Hold time | Time the relay stays activated |
| Sequence enabled | Enables a repetitive cycle (on / off) |
| Seq. delay / Seq. hold time | Times of each cycle of the sequence |
| Repetitions | Number of cycles |

The fixed outputs are: Alarm relay Risk 1, 2 and 3, and Burglary relay. On modular equipment, the relays of the modules also appear (*M_O1 - Relay 1*, etc.).

## Burglary zones

![Burglary zones](img/zonas-robo.png)
<!-- CAPTURA: reemplazar img/zonas-robo.png por foto real -->

| Field | Description |
|---|---|
| Enabled | Enables the zone |
| Zone name | Name shown in the events |
| Devices to trigger | How many devices must detect to trigger the alarm (0 to 10) |
| Camera URL | Associated camera (optional) |
