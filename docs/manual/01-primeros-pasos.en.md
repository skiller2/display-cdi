---
title: First steps
orden: '01'
---

# First steps

## Power on

When powered on, the display shows a start screen with a progress bar while it connects to the panel and loads data:

1. **Connecting to the panel...**: waits for the first response from the panel.
2. **Loading status...**: general system status.
3. **Loading lines and inputs...**: names and status of each line and input.
4. **Loading users...**: users allowed to enter codes.

![Start screen](img/splash.png)
<!-- CAPTURA: reemplazar img/splash.png por foto real (incluye el logo, que no aparece en la imagen generada) -->

When finished, it moves on its own to the [main screen](02-pantalla-principal.md).

!!! tip "An alarm is never hidden"
    If an alarm or extinguishing event arrives during startup, the start screen is cut short and the status is shown immediately. The rest of the data keeps loading in the background.

## Using the touchscreen

- **Tap**: a short touch with your fingertip. No need to press hard.
- **Swipe**: long lists (alerts, settings forms) scroll by dragging up or down.
- **Type**: tapping a text field opens an on-screen keyboard.
- **Back**: on settings screens, **Close** or **Back** returns to the previous screen.

## Screen off (power saving)

If nobody touches the display for a while, the screen backlight turns off. The device **keeps working** normally: the panel keeps monitoring and the display keeps receiving events.

To turn it on, touch anywhere on the screen.

!!! warning "Wake the screen on an empty area"
    The touch that wakes the screen also counts as a normal touch. To avoid pressing a button by accident, touch the center of the screen, away from the buttons at the top.

## Access codes (PIN)

Actions that change something in the system ask for a code:

| Level | Can |
|---|---|
| **Level 1** | Reset and run tests |
| **Level 2** | Everything above, plus enter Settings |

Accepting an event (**ACK**) does not ask for a code.

Users and their codes are managed in [Access codes](06-usuarios.md). If you do not know your code, ask the person in charge of the installation.

### How to enter the code

1. Tap the action button (for example, Reset). The numeric keypad appears.
2. Choose your user in the drop-down list at the top.
3. Type the code with the numbers. Each number appears as a dot.
4. Tap **✔** to confirm.

![Code keypad](img/pin.png)
<!-- CAPTURA: reemplazar img/pin.png por foto real del teclado PIN -->

- **⌫** deletes the last number.
- **✕** (top right) cancels and closes the keypad.

If the code is wrong, or the user does not have the required level, the field border flashes red and the code is cleared so you can try again.

![Wrong code](img/pin-error.png)
<!-- CAPTURA: reemplazar img/pin-error.png por foto real con el borde rojo -->
