---
title: Main screen
orden: '02'
---

# Main screen

This is the screen you always see. It shows **only what needs attention**: if everything is normal, the screen stays clean and green.

## Parts of the screen

![Parts of the main screen](img/main-alarma.png)
<!-- CAPTURA: reemplazar img/main-alarma.png por foto real; ideal con flechas numeradas sobre cada parte -->

| Part | What it shows |
|---|---|
| **Alerts** and time | Title and current panel time (HH:MM:SS) |
| **AUT / MAN** | Panel mode: **AUT** (green) automatic, **MAN** (red) manual |
| Four buttons | ACK, Reset, Test and Settings. See [Commands](03-comandos.md) |
| Alert list | One bar for each active event |
| Background color | The most serious status of the system |

## Background color

The background changes according to the most serious event at that moment:

| Background | Meaning |
|---|---|
| 🟥 **Red** | There is at least one **alarm**, extinguishing or burglary event |
| 🟧 **Orange** | There is a **pre-alarm** |
| 🟨 **Yellow** | There is a **fault** (open line, short circuit, battery, power...) |
| 🟩 **Green** | Everything normal, or only informational notices (for example, equipment in test) |
| ⬜ **Gray** | Unknown status: no data from the panel, or a Reset was just sent |

## Everything normal

With no events, the screen stays green and shows the installation name and the text **Equipment normalized**.

![Equipment normalized](img/main-normal.png)
<!-- CAPTURA: reemplazar img/main-normal.png por foto real en estado normal -->

## Alert bars

Each bar shows an icon, the line or input name in bold and, below it, the status. Bars are sorted by severity (red, orange, yellow, green) and, within each color, by name. If they do not all fit, swipe the list up.

![Screen with faults](img/main-falla.png)
<!-- CAPTURA: reemplazar img/main-falla.png por foto real con fallas -->

Only **enabled** lines and inputs that are **not** in normal state appear.

### Detection line states

| Color | State |
|---|---|
| Red | Alarm, technical alarm, burglary, open door, presence, temperature, low cylinder / network pressure, supply cut-off, evacuation |
| Orange | Pre-alarm |
| Yellow | Open line, shorted line, excluded |

### Input states

| Color | State |
|---|---|
| Red | Alarm, technical alarm, manual release button (MRB), abort |
| Yellow | Fault, excluded |

### General equipment status

Besides lines and inputs, bars appear for problems of the equipment itself:

| Bar | Color | Meaning |
|---|---|---|
| Fault - Disconnection | Yellow | An element is disconnected |
| Fault - Earth leakage | Yellow | An earth leakage was detected in the wiring |
| Battery - Fault NN% | Yellow | Battery problem; shows the charge |
| Power - Fault | Yellow | Main power is missing |
| Network - Fault | Yellow | The panel lost its network connection |
| M_I1, M_I2, M_O1, M_O2 - Disconnection | Yellow | An expansion module does not respond (modular equipment only) |
| Extinguishing | Red | Extinguishing was activated |
| Equipment in test | Green | The panel is in test mode |

## No connection to the panel

If the display stops receiving data from the panel for a few seconds, the yellow bar **No connection to the panel** appears at the very top and the background turns gray.

![No connection to the panel](img/main-sin-conexion.png)
<!-- CAPTURA: reemplazar img/main-sin-conexion.png por foto real -->

The display reconnects on its own when the panel responds again and reloads the data. If the bar does not go away, see [Troubleshooting](10-problemas.md#no-connection-to-the-panel).

!!! danger "Important"
    While **No connection to the panel** is shown, the display does **not** reflect the real status of the system. Check the CDI panel directly.
