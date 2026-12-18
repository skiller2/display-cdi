---
title: Pantalla principal
orden: '99'
---

# Pantalla principal

Es la pantalla que se ve siempre. Muestra **solo lo que necesita atención**: si todo está normal, la pantalla queda verde y limpia.

## Partes de la pantalla

![Partes de la pantalla principal](img/main-alarma.png)
<!-- CAPTURA: reemplazar img/main-alarma.png por foto real; ideal con flechas numeradas sobre cada parte -->

| Parte | Qué muestra |
|---|---|
| **Alertas** y hora | Título y hora actual de la central (HH:MM:SS) |
| **AUT / MAN** | Modo de la central: **AUT** (verde) automático, **MAN** (rojo) manual |
| Cuatro botones | ACK, Reset, Test y Configuración. Ver [Comandos](03-comandos.md) |
| Lista de alertas | Una barra por cada evento activo |
| Color de fondo | El estado más grave del sistema |

## Color de fondo

El fondo cambia según el evento más grave que haya en ese momento:

| Fondo | Significa |
|---|---|
| 🟥 **Rojo** | Hay al menos una **alarma**, extinción o robo |
| 🟧 **Naranja** | Hay una **pre alarma** |
| 🟨 **Amarillo** | Hay una **falla** (línea abierta, en corto, batería, alimentación...) |
| 🟩 **Verde** | Todo normal, o solo avisos informativos (por ejemplo, equipo en prueba) |
| ⬜ **Gris** | Estado desconocido: sin datos de la central, o recién enviado un Reset |

## Todo normal

Sin eventos, la pantalla queda verde y muestra el nombre de la instalación y el texto **Equipo normalizado**.

![Equipo normalizado](img/main-normal.png)
<!-- CAPTURA: reemplazar img/main-normal.png por foto real en estado normal -->

## Barras de alerta

Cada barra muestra un ícono, el nombre de la línea o entrada en negrita y, debajo, el estado. Las barras se ordenan por gravedad (rojo, naranja, amarillo, verde) y, dentro de cada color, por nombre. Si no entran todas, deslizá la lista hacia arriba.

![Pantalla con fallas](img/main-falla.png)
<!-- CAPTURA: reemplazar img/main-falla.png por foto real con fallas -->

Solo aparecen las líneas y entradas **habilitadas** que **no** están en estado normal.

### Estados de las líneas de detección

| Color | Estado |
|---|---|
| Rojo | Alarma, alarma técnica, robo, puerta abierta, presencia, temperatura, baja presión cilindro / red, corte de suministro, evacuación |
| Naranja | Pre alarma |
| Amarillo | Línea abierta, línea en corto, excluida |

### Estados de las entradas

| Color | Estado |
|---|---|
| Rojo | Alarma, alarma técnica, pulsador de descarga manual (PDM), aborto |
| Amarillo | Falla, excluida |

### Estado general del equipo

Además de las líneas y entradas, aparecen barras por problemas del propio equipo:

| Barra | Color | Significa |
|---|---|---|
| Falla - Desconexión | Amarillo | Hay un elemento desconectado |
| Falla - Fuga a tierra | Amarillo | Se detectó una fuga a tierra en el cableado |
| Batería - Falla NN% | Amarillo | Batería con problema; muestra la carga |
| Alimentación - Falla | Amarillo | Falta la alimentación principal |
| Red - Falla | Amarillo | La central perdió la conexión de red |
| M_I1, M_I2, M_O1, M_O2 - Desconexión | Amarillo | Un módulo de expansión no responde (solo equipos modulares) |
| Extinción | Rojo | Se activó la extinción |
| Equipo en prueba | Verde | La central está en modo test |

## Sin conexión con la central

Si el display deja de recibir datos de la central durante unos segundos, aparece arriba de todo la barra amarilla **Sin conexión con la central** y el fondo se pone gris.

![Sin conexión con la central](img/main-sin-conexion.png)
<!-- CAPTURA: reemplazar img/main-sin-conexion.png por foto real -->

El display se reconecta solo cuando la central vuelve a responder y recarga los datos. Si la barra no desaparece, ver [Solución de problemas](10-problemas.md#sin-conexion-con-la-central).

!!! danger "Importante"
    Mientras se muestra **Sin conexión con la central**, el display **no** refleja el estado real del sistema. Revisá el panel CDI directamente.
