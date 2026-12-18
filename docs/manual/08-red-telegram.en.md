---
title: Network, internet and Telegram
orden: '08'
---

# Network, internet and Telegram

## Panel network

Configures the WiFi connection **of the panel** (not of the display). Menu: **Settings → Panel network**.

![Panel network](img/red.png)
<!-- CAPTURA: reemplazar img/red.png por foto real -->

**WiFi network**: the building network the panel connects to.

| Field | Description |
|---|---|
| SSID | WiFi network name |
| Password | Network password |

**WiFi AP**: the panel's own network, to connect directly to it with a phone or laptop.

| Field | Description |
|---|---|
| Enabled | Enables the panel's own network |
| SSID | Name of the own network (up to 25 characters; the panel adds a suffix) |
| Password | Password. With WPA2 security, **9 characters or more** |
| Security | **OPEN** (no password) or **WPA2** (recommended) |

**Show passwords** shows the passwords in clear text while you edit them.

!!! warning "Characters not allowed"
    Do not use quotes (`"`), backslash (`\`) or `%` in names and passwords.

!!! tip "Be careful when changing the network"
    If the password or the network name is mistyped, the panel loses internet (and with it Telegram and remote access). Check the data with **Show passwords** before saving.

## Panel on the internet

If the panel has an internet connection, this button shows a **QR code**. Scan it with your phone to open the internet version of the panel.

<!-- CAPTURA PENDIENTE: img/qr.png — ventana con el código QR. Sacar foto del display real (el QR depende de cada central) -->
!!! info "Screenshot pending"
    Pop-up window with the panel's QR code.

If the button appears disabled, the panel does not have internet yet: check the [Panel network](#panel-network).

## Telegram

The panel can send event notices to a Telegram chat. Menu: **Settings → Telegram**.

![Telegram](img/telegram.png)
<!-- CAPTURA: reemplazar img/telegram.png por foto real -->

| Field | Description |
|---|---|
| Enabled | Enables Telegram notices |
| Token | Telegram bot token |
| Chat ID | Identifier of the chat or group that receives the notices |
| Show token | Shows the token in clear text while you edit it |

The token and the Chat ID are provided by whoever administers the Telegram bot. For it to work, the panel needs internet.
