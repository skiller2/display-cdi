---
title: 'Instalación: líneas, entradas y salidas'
orden: '99'
---

# Instalación: líneas, entradas y salidas

Estas pantallas definen cómo está armada la instalación. Normalmente las configura el instalador una sola vez. Ver antes [Cómo funcionan las pantallas de configuración](04-configuracion.md#como-funcionan-las-pantallas-de-configuracion).

## General

Datos de la instalación. La pantalla es larga: deslizá hacia abajo para ver todos los campos.

![Configuración general](img/general.png)
<!-- CAPTURA: reemplazar img/general.png por foto real; agregar una segunda captura con la parte de abajo (notas e información) -->

| Campo | Descripción |
|---|---|
| Nombre de Instalación | Se muestra en la pantalla principal cuando todo está normal |
| Manuales de Sistema en URL | Dirección web de los manuales del sistema |
| Planilla Extintores, Mangueras de Incendio y EFAISA | Dirección web de la planilla de control |
| Ubicación de Equipo | Dónde está instalado el panel |
| URL cloud | Dirección del servicio en la nube |
| Filtrar líneas | Activa el filtro de detección de las líneas |
| Relé de corte | Habilita el relé de corte |
| Fecha y Hora | Fecha y hora actuales de la central (solo lectura) |
| Tipo de sistema | Cantidad de líneas y entradas que tiene el equipo (solo lectura) |
| Notas | Texto libre para el personal de la instalación |

Al final se muestra información técnica de la central (memoria y versión).

## Líneas de detección

![Líneas de detección](img/lineas.png)
<!-- CAPTURA: reemplazar img/lineas.png por foto real -->

| Campo | Descripción |
|---|---|
| Habilitar filtro de detección | Aplica a **todas** las líneas. Una alarma o falla se confirma solo si dura 5 segundos. Evita falsas alarmas por ruidos breves |
| Habilitada | Si está desmarcada, la línea no se vigila y no aparece en la pantalla principal |
| Doble sensado | Modo de detección por doble sensor |
| Nombre de línea | Nombre que aparece en las barras de alerta. Usá nombres claros: *Depósito*, *Planta alta* |
| URL de cámara | Dirección de una cámara asociada a la línea (opcional) |

## Entradas

![Entradas](img/entradas.png)
<!-- CAPTURA: reemplazar img/entradas.png por foto real; mostrar la lista desplegable de tipos abierta -->

| Campo | Descripción |
|---|---|
| Habilitada | Si está desmarcada, la entrada se ignora |
| Nombre de entrada | Nombre que aparece en las barras de alerta |
| Tipo de entrada | Función de la entrada: alarma, alarma técnica, falla, pulsador de descarga manual, etc. |
| Zona | Zona a la que pertenece (según el tipo) |
| URL de cámara | Cámara asociada (opcional) |

## Timers de salidas

Configura cuándo y por cuánto tiempo se activa cada relé de salida.

![Timers de salidas](img/salidas.png)
<!-- CAPTURA: reemplazar img/salidas.png por foto real -->

| Campo | Descripción |
|---|---|
| Habilitada | Activa el uso de la salida |
| Nombre de salida | Nombre descriptivo (*Sirena*, *Corte de gas*) |
| Retardo | Tiempo de espera antes de activar el relé |
| Permanencia | Tiempo que el relé queda activado |
| Secuencia habilitada | Activa un ciclo repetitivo (encendido / apagado) |
| Sec. retardo / Sec. permanencia | Tiempos de cada ciclo de la secuencia |
| Repeticiones | Cantidad de ciclos |

Las salidas fijas son: Relé alarma Riesgo 1, 2 y 3, y Relé Robo. En equipos modulares también aparecen los relés de los módulos (*M_O1 - Relé 1*, etc.).

## Zonas de robo

![Zonas de robo](img/zonas-robo.png)
<!-- CAPTURA: reemplazar img/zonas-robo.png por foto real -->

| Campo | Descripción |
|---|---|
| Habilitada | Activa la zona |
| Nombre de zona | Nombre que aparece en los eventos |
| Dispositivos para activar | Cuántos dispositivos deben detectar para disparar la alarma (0 a 10) |
| URL de cámara | Cámara asociada (opcional) |
