---
title: Reports and maintenance
orden: '09'
---

# Reports and maintenance

## Reports

Event history stored in the panel. Menu: **Settings → Reports**.

![Reports](img/reportes.png)
<!-- CAPTURA: reemplazar img/reportes.png por foto real -->

Each row has:

| Column | Description |
|---|---|
| Date and time | When the event happened |
| Source | Line, input or zone that generated it. *System - Local* are actions done on the panel or the display; *System - Remote*, from the web |
| Status | What happened: alarm, fault, acceptance, reset, test... |

Alarm rows are marked in red and fault rows in yellow.

Reports are shown 15 at a time, from newest to oldest:

- **Older >** shows the previous 15.
- **< Newer** goes back toward the most recent ones.
- **Refresh** starts again from the newest.

If **No response: tap Refresh** appears, tap **Refresh**.

## System

Technical information of the display (**SCREEN**) and the panel (**PANEL**): version, uptime, memory, network, time, reason for the last restart. It is mainly useful for technical service. Menu: **Settings → System**.

![System information](img/sistema.png)
<!-- CAPTURA: reemplazar img/sistema.png por foto real (la imagen generada no tiene datos) -->

If you call technical service, keep this screen at hand: they may ask for the version or the reason for the last restart.

## Language

Changes the display language: **Español**, **English**, **Português** or **Italiano**. Menu: **Settings → Language**.

![Language selection](img/idioma.png)
<!-- CAPTURA: reemplazar img/idioma.png por foto real -->

When you choose a language, the display restarts and comes back in the new language. **Cancel** closes without changes. The language of the panel and of the web does not change.

## Factory reset

!!! danger "Erases the whole configuration"
    Restores the **panel** to factory values: users, WiFi, Telegram and the rest of the configuration are erased. It cannot be undone.

Menu: **Settings → Factory reset** (red button).

![Factory reset confirmation](img/fabrica.png)
<!-- CAPTURA: reemplazar img/fabrica.png por foto real -->

1. Tap **Factory reset**. The display asks **Are you sure?**
2. Tap **Yes** to continue or **No** to cancel.
3. The display shows **Sending...**, then **Panel restarting...** and, when the panel is back, **Panel connected**. There is no progress percentage: wait without touching anything.
4. When finished, a check mark appears and it returns to the main screen.

<!-- CAPTURA PENDIENTE: img/fabrica-progreso.png — animación de restauración en curso y tilde final -->
!!! info "Screenshot pending"
    Restore-in-progress screen (animation) and completion check mark.

If **Error restoring** or **The panel did not come back: check** appears, check the panel and try again.

After restoring, the access codes go back to the factory ones: ask the installer for them and change them as soon as possible.
