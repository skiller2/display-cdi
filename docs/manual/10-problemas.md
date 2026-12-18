---
title: Solución de problemas
orden: '99'
---

# Solución de problemas

## La pantalla está negra

- Probablemente está en **ahorro de energía**. Tocá el centro de la pantalla.
- Si no enciende, verificá que el panel CDI tenga alimentación.

## Sin conexión con la central A

La barra amarilla **Sin conexión con la central** indica que el display no recibe datos.

1. Esperá unos segundos: el display se reconecta solo.
2. Verificá que la central esté encendida.
3. Si sigue igual, avisá al servicio técnico: puede ser el cable entre el display y la central.

Mientras dure, **revisá el estado directamente en el panel**.

## El fondo quedó gris

- Justo después de un **Reset** es normal: se pone gris hasta que la central manda el nuevo estado.
- Si queda gris mucho tiempo, ver [Sin conexión con la central](#sin-conexion-con-la-central).

## El código no funciona

- Verificá que elegiste **tu usuario** en la lista antes de escribir el código.
- Para **Configuración** hace falta un usuario de **nivel 2**; con nivel 1 el código se rechaza.
- Si olvidaste el código, pedile a un usuario nivel 2 que lo cambie desde [Códigos de acceso](06-usuarios.md).

## Un botón no responde

Después de ACK, Reset o Test el botón queda bloqueado unos 2 segundos. Esperá y volvé a tocar.

## Una línea o entrada no aparece cuando debería

- Solo se muestran las líneas y entradas **habilitadas** que **no** están normales.
- Revisá en [Configuración](05-instalacion.md) que esté marcada **Habilitada**.

## No se guarda la configuración

| Mensaje | Causa probable |
| --- | --- |
| Falta un usuario nivel 2 | Siempre debe quedar al menos uno |
| Texto demasiado largo | Acortar el texto |
| Demasiados cambios: guardar por partes | Guardar lo hecho y seguir |
| Sin respuesta al guardar | La central no respondió; verificar la conexión y reintentar |

## Central en internet aparece deshabilitado

La central no tiene internet. Revisá la [Red central](08-red-telegram.md#red-central).
