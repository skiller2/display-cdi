---
title: Primeros pasos
orden: '01'
---

# Primeros pasos

## Encendido

Al encenderse, el display muestra una pantalla de inicio con una barra de progreso mientras se conecta con la central y carga los datos:

1. **Conectando con la central...**: espera la primera respuesta de la central.
2. **Cargando estado...**: estado general del sistema.
3. **Cargando líneas y entradas...**: nombres y estado de cada línea y entrada.
4. **Cargando usuarios...**: usuarios habilitados para ingresar códigos.

![Pantalla de inicio](img/splash.png)
<!-- CAPTURA: reemplazar img/splash.png por foto real (incluye el logo, que no aparece en la imagen generada) -->

Al terminar pasa sola a la [pantalla principal](02-pantalla-principal.md).

!!! tip "Una alarma nunca queda tapada"
    Si durante el arranque llega una alarma o una extinción, la pantalla de inicio se corta y se muestra el estado de inmediato. La carga del resto de los datos sigue en segundo plano.

## Uso de la pantalla táctil

- **Tocar**: un toque corto con la yema del dedo. No hace falta presionar fuerte.
- **Deslizar**: las listas largas (alertas, formularios de configuración) se desplazan arrastrando hacia arriba o hacia abajo.
- **Escribir**: al tocar un campo de texto aparece un teclado en pantalla.
- **Volver**: en las pantallas de configuración, **Cerrar** o **Volver** regresa a la pantalla anterior.

## Pantalla apagada (ahorro de energía)

Si nadie toca el display durante un rato, la luz de la pantalla se apaga. El equipo **sigue funcionando** con normalidad: la central continúa vigilando y el display sigue recibiendo eventos.

Para encenderla, tocá la pantalla en cualquier lugar.

!!! warning "Despertá la pantalla en una zona vacía"
    El toque que enciende la pantalla también cuenta como toque normal. Para no presionar un botón sin querer, tocá en el centro de la pantalla, lejos de los botones de la parte superior.

## Códigos de acceso (PIN)

Las acciones que cambian algo en el sistema piden un código:

| Nivel | Puede |
|---|---|
| **Nivel 1** | Resetear y hacer pruebas |
| **Nivel 2** | Todo lo anterior y entrar a Configuración |

Aceptar un evento (**ACK**) no pide código.

Los usuarios y sus códigos se administran desde [Códigos de acceso](06-usuarios.md). Si no conocés tu código, pedíselo al responsable de la instalación.

### Cómo ingresar el código

1. Tocá el botón de la acción (por ejemplo, Reset). Aparece el teclado numérico.
2. Elegí tu usuario en la lista desplegable de arriba.
3. Escribí el código con los números. Cada número aparece como un punto.
4. Tocá **✔** para confirmar.

![Teclado de código](img/pin.png)
<!-- CAPTURA: reemplazar img/pin.png por foto real del teclado PIN -->

- **⌫** borra el último número.
- **✕** (arriba a la derecha) cancela y cierra el teclado.

Si el código es incorrecto, o el usuario no tiene el nivel necesario, el borde del campo parpadea en rojo y el código se borra para volver a intentar.

![Código incorrecto](img/pin-error.png)
<!-- CAPTURA: reemplazar img/pin-error.png por foto real con el borde rojo -->
