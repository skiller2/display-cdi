---
title: Reportes y mantenimiento
orden: '09'
---

# Reportes y mantenimiento

## Reportes

Historial de eventos guardado en la central. Menú: **Configuración → Reportes**.

![Reportes](img/reportes.png)
<!-- CAPTURA: reemplazar img/reportes.png por foto real -->

Cada fila tiene:

| Columna | Descripción |
|---|---|
| Fecha y Hora | Cuándo ocurrió el evento |
| Origen | Línea, entrada o zona que lo generó. *Sistema - Local* son acciones hechas en el panel o el display; *Sistema - Remoto*, desde la web |
| Estado | Qué pasó: alarma, falla, aceptación, reset, test... |

Las filas de alarma se marcan en rojo y las de falla en amarillo.

Los reportes se muestran de a 15, del más nuevo al más viejo:

- **Viejos >** muestra los 15 anteriores.
- **< Nuevos** vuelve hacia los más recientes.
- **Actualizar** vuelve a empezar desde el más nuevo.

Si aparece **Sin respuesta: tocar Actualizar**, tocá **Actualizar**.

## Sistema

Información técnica del display (**PANTALLA**) y de la central (**CENTRAL**): versión, tiempo encendido, memoria, red, hora, motivo del último reinicio. Sirve sobre todo al servicio técnico. Menú: **Configuración → Sistema**.

![Información del sistema](img/sistema.png)
<!-- CAPTURA: reemplazar img/sistema.png por foto real (la imagen generada no tiene datos) -->

Si llamás al servicio técnico, tené a mano esta pantalla: te pueden pedir la versión o el motivo del último reinicio.

## Idioma

Cambia el idioma del display: **Español**, **English**, **Português** o **Italiano**. Menú: **Configuración → Idioma**.

![Selección de idioma](img/idioma.png)
<!-- CAPTURA: reemplazar img/idioma.png por foto real -->

Al elegir un idioma, el display se reinicia y vuelve en el idioma nuevo. **Cancelar** cierra sin cambios. El idioma de la central y de la web no cambia.

## Valores de fábrica

!!! danger "Borra toda la configuración"
    Restablece la **central** a valores de fábrica: se borran usuarios, WiFi, Telegram y el resto de la configuración. No se puede deshacer.

Menú: **Configuración → Valores de fábrica** (botón rojo).

![Confirmación de valores de fábrica](img/fabrica.png)
<!-- CAPTURA: reemplazar img/fabrica.png por foto real -->

1. Tocá **Valores de fábrica**. El display pregunta **¿Estás seguro?**
2. Tocá **Sí** para continuar o **No** para cancelar.
3. El display muestra **Enviando...**, luego **Central reiniciando...** y, cuando la central vuelve, **Central conectada**. No hay porcentaje de avance: esperá sin tocar.
4. Al terminar aparece un tilde y se vuelve a la pantalla principal.

<!-- CAPTURA PENDIENTE: img/fabrica-progreso.png — animación de restauración en curso y tilde final -->
!!! info "Captura pendiente"
    Pantalla de restauración en curso (animación) y tilde de finalizado.

Si aparece **Error al restaurar** o **La central no volvió: verificar**, revisá el panel y volvé a intentar.

Después de restaurar, los códigos de acceso vuelven a los de fábrica: pedíselos al instalador y cambialos cuanto antes.
