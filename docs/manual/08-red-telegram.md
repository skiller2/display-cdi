---
title: Red, internet y Telegram
orden: '99'
---

# Red, internet y Telegram

## Red central

Configura la conexión WiFi **de la central** (no del display). Menú: **Configuración → Red central**.

![Red central](img/red.png)
<!-- CAPTURA: reemplazar img/red.png por foto real -->

**Red WiFi**: la red del edificio a la que se conecta la central.

| Campo | Descripción |
|---|---|
| SSID | Nombre de la red WiFi |
| Clave | Contraseña de la red |

**AP WiFi**: red propia que crea la central, para conectarse directamente a ella con un celular o notebook.

| Campo | Descripción |
|---|---|
| Habilitada | Activa la red propia de la central |
| SSID | Nombre de la red propia (hasta 25 caracteres; la central le agrega un sufijo) |
| Clave | Contraseña. Con seguridad WPA2, **9 caracteres o más** |
| Seguridad | **OPEN** (sin clave) o **WPA2** (recomendado) |

**Mostrar claves** muestra las contraseñas en claro mientras las editás.

!!! warning "Caracteres no permitidos"
    En nombres y claves no uses comillas (`"`), barra invertida (`\`) ni `%`.

!!! tip "Cuidado al cambiar la red"
    Si la clave o el nombre de la red quedan mal escritos, la central pierde internet (y con eso Telegram y el acceso remoto). Revisá los datos con **Mostrar claves** antes de guardar.

## Central en internet

Si la central tiene conexión a internet, este botón muestra un **código QR**. Escanealo con el celular para abrir la versión en internet de la central.

<!-- CAPTURA PENDIENTE: img/qr.png — ventana con el código QR. Sacar foto del display real (el QR depende de cada central) -->
!!! info "Captura pendiente"
    Ventana emergente con el código QR de la central.

Si el botón aparece deshabilitado, la central todavía no tiene internet: revisá la [Red central](#red-central).

## Telegram

La central puede enviar avisos de eventos a un chat de Telegram. Menú: **Configuración → Telegram**.

![Telegram](img/telegram.png)
<!-- CAPTURA: reemplazar img/telegram.png por foto real -->

| Campo | Descripción |
|---|---|
| Habilitada | Activa los avisos por Telegram |
| Token | Token del bot de Telegram |
| Chat ID | Identificador del chat o grupo que recibe los avisos |
| Mostrar token | Muestra el token en claro mientras lo editás |

El token y el Chat ID los provee quien administra el bot de Telegram. Para que funcione, la central necesita internet.
