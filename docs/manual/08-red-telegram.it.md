---
title: Rete, internet e Telegram
orden: '08'
---

# Rete, internet e Telegram

## Rete della centrale

Configura la connessione WiFi **della centrale** (non del display). Menu: **Impostazioni → Rete della centrale**.

![Rete della centrale](img/red.png)
<!-- CAPTURA: reemplazar img/red.png por foto real -->

**Rete WiFi**: la rete dell'edificio a cui si collega la centrale.

| Campo | Descrizione |
|---|---|
| SSID | Nome della rete WiFi |
| Password | Password della rete |

**AP WiFi**: rete propria creata dalla centrale, per collegarsi direttamente ad essa con un cellulare o un notebook.

| Campo | Descrizione |
|---|---|
| Abilitata | Attiva la rete propria della centrale |
| SSID | Nome della rete propria (fino a 25 caratteri; la centrale aggiunge un suffisso) |
| Password | Password. Con sicurezza WPA2, **9 caratteri o più** |
| Sicurezza | **OPEN** (senza password) o **WPA2** (consigliato) |

**Mostra password** mostra le password in chiaro mentre le modifichi.

!!! warning "Caratteri non consentiti"
    In nomi e password non usare virgolette (`"`), barra rovesciata (`\`) né `%`.

!!! tip "Attenzione quando cambi la rete"
    Se la password o il nome della rete vengono scritti male, la centrale perde internet (e con esso Telegram e l'accesso remoto). Controlla i dati con **Mostra password** prima di salvare.

## Centrale su internet

Se la centrale ha connessione a internet, questo pulsante mostra un **codice QR**. Scansionalo con il cellulare per aprire la versione della centrale su internet.

<!-- CAPTURA PENDIENTE: img/qr.png — ventana con el código QR. Sacar foto del display real (el QR depende de cada central) -->
!!! info "Schermata in sospeso"
    Finestra a comparsa con il codice QR della centrale.

Se il pulsante appare disabilitato, la centrale non ha ancora internet: controlla la [Rete della centrale](#rete-della-centrale).

## Telegram

La centrale può inviare avvisi di eventi a una chat di Telegram. Menu: **Impostazioni → Telegram**.

![Telegram](img/telegram.png)
<!-- CAPTURA: reemplazar img/telegram.png por foto real -->

| Campo | Descrizione |
|---|---|
| Abilitata | Attiva gli avvisi tramite Telegram |
| Token | Token del bot di Telegram |
| Chat ID | Identificativo della chat o del gruppo che riceve gli avvisi |
| Mostra token | Mostra il token in chiaro mentre lo modifichi |

Il token e il Chat ID sono forniti da chi amministra il bot di Telegram. Perché funzioni, la centrale ha bisogno di internet.
