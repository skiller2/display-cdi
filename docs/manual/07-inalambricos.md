---
title: Dispositivos inalámbricos
orden: '99'
---

# Dispositivos inalámbricos

La central puede trabajar con pulsadores y detectores inalámbricos, agrupados en zonas.

## Zonas inalámbricas

Menú: **Configuración → Zonas inalam.**

![Zonas inalámbricas](img/zonas-inalambricas.png)
<!-- CAPTURA: reemplazar img/zonas-inalambricas.png por foto real -->

| Campo | Descripción |
|---|---|
| Habilitada | Activa la zona |
| Nombre de zona | Nombre que aparece en los eventos |
| Dispositivos para activar | Cuántos dispositivos de la zona deben detectar para disparar la alarma |
| URL de cámara | Cámara asociada (opcional) |

## Dispositivos inalámbricos

Menú: **Configuración → Dispos. inalam.**

La pantalla muestra una tabla con todos los dispositivos conocidos: dirección (MAC), si está habilitado, nombre, tipo y zona.

![Lista de dispositivos inalámbricos](img/dispositivos.png)
<!-- CAPTURA: reemplazar img/dispositivos.png por foto real con dispositivos cargados -->

- **Actualizar** vuelve a pedir la lista a la central.
- **Tocar una fila** abre el dispositivo para editarlo.

### Emparejar un dispositivo nuevo

1. Tocá **Emparejar**. La central queda **20 segundos** buscando dispositivos (estado *Emparejando 20 s...*).
2. Durante ese tiempo, activá el dispositivo nuevo según su manual (por ejemplo, presionando su botón de emparejamiento).
3. El dispositivo detectado aparece en la tabla como **Sin registrar**.
4. Tocá su fila, completá los datos y tocá **Guardar** (ver abajo).

### Editar o registrar un dispositivo

![Editar dispositivo](img/dispositivo-editar.png)
<!-- CAPTURA: reemplazar img/dispositivo-editar.png por foto real -->

| Campo | Descripción |
|---|---|
| Habilitado | Si está desmarcado, la central ignora el dispositivo |
| Nombre del dispositivo | Nombre descriptivo (*Pulsador hall*) |
| MAC | Dirección del dispositivo (la completa la central) |
| Tipo | **Pulsador** o **Detector** |
| Zona | Zona inalámbrica a la que pertenece |

- **Guardar** guarda solo este dispositivo.
- **Eliminar** lo da de baja: tocá **Eliminar** y después **Confirmar** (*Tocar Confirmar para eliminar*).
- **Cancelar** cierra sin cambios.
