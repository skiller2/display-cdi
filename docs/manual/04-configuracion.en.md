---
title: Settings
orden: '04'
---

# Settings

From the display you can configure almost everything that can be configured from the panel's web page. To enter: **blue gear** button on the main screen and a **level 2** code.

![Settings menu](img/config.png)
<!-- CAPTURA: reemplazar img/config.png por foto real del menú -->

| Button | What it is for | Chapter |
|---|---|---|
| General | Installation name, location, notes, general options | [General](05-instalacion.md#general) |
| Detection lines | Name, enabling and mode of each line | [Lines](05-instalacion.md#detection-lines) |
| Inputs | Name, type and zone of each input | [Inputs](05-instalacion.md#inputs) |
| Output timers | Delays and sequences of the relays | [Outputs](05-instalacion.md#output-timers) |
| Burglary zones | Name and devices of each burglary zone | [Burglary zones](05-instalacion.md#burglary-zones) |
| Access codes | Users and PIN codes | [Users](06-usuarios.md) |
| Wireless zones | Zones of the wireless devices | [Wireless](07-inalambricos.md) |
| Wireless devices | Pair and edit wireless devices | [Wireless](07-inalambricos.md#wireless-devices) |
| Panel network | Panel WiFi | [Network and notices](08-red-telegram.md) |
| Panel on the internet | QR code to open the panel from a phone | [Network and notices](08-red-telegram.md#panel-on-the-internet) |
| Telegram | Telegram notices | [Network and notices](08-red-telegram.md#telegram) |
| Reports | Event history | [Reports](09-reportes.md) |
| System | Technical information of the display and panel | [Maintenance](09-reportes.md#system) |
| Language | Display language | [Maintenance](09-reportes.md#language) |
| Factory reset | Erases the whole panel configuration | [Maintenance](09-reportes.md#factory-reset) |

**Back** returns to the main screen.

## How the settings screens work

All settings screens are used the same way:

1. When opened, they show **Loading...** while requesting data from the panel. When it arrives, they show **Ready**.
2. Change the fields you need. Tapping a text field opens the keyboard.
3. Tap **Save**. The status changes to **Saving...** and then **Saved**.
4. Tap **Close** to return to the menu.

!!! warning "Changes are not saved automatically"
    If you tap **Close** without **Save**, the changes are lost.

### Screens with several records

Lines, inputs, outputs, zones and users show **one record at a time**. The title tells you which one you are viewing, for example *Line 3 (3 of 8)*.

- **<** and **>** go to the previous or next record.
- You can change several records and save them all together with a single **Save**.
- If **Too many changes: save in parts** appears, save what you have done so far and continue.

### Status messages

| Message | What to do |
|---|---|
| No data from the panel, retrying... | Wait; the display retries on its own |
| No changes | There is nothing new to save |
| Text too long | Shorten the text in the field |
| Error saving / No response when saving | Check the connection with the panel and save again |
| No response: check the panel | The panel does not respond; see [Troubleshooting](10-problemas.md) |
