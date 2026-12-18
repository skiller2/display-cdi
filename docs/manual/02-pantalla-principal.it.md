---
title: Schermata principale
orden: '02'
---

# Schermata principale

È la schermata che si vede sempre. Mostra **solo ciò che richiede attenzione**: se tutto è normale, lo schermo resta verde e pulito.

## Parti della schermata

![Parti della schermata principale](img/main-alarma.png)
<!-- CAPTURA: reemplazar img/main-alarma.png por foto real; ideal con flechas numeradas sobre cada parte -->

| Parte | Cosa mostra |
|---|---|
| **Avvisi** e ora | Titolo e ora attuale della centrale (HH:MM:SS) |
| **AUT / MAN** | Modalità della centrale: **AUT** (verde) automatica, **MAN** (rosso) manuale |
| Quattro pulsanti | ACK, Reset, Test e Impostazioni. Vedi [Comandi](03-comandos.md) |
| Elenco avvisi | Una barra per ogni evento attivo |
| Colore di sfondo | Lo stato più grave del sistema |

## Colore di sfondo

Lo sfondo cambia in base all'evento più grave del momento:

| Sfondo | Significa |
|---|---|
| 🟥 **Rosso** | C'è almeno un **allarme**, estinzione o furto |
| 🟧 **Arancione** | C'è un **preallarme** |
| 🟨 **Giallo** | C'è un **guasto** (linea aperta, in corto, batteria, alimentazione...) |
| 🟩 **Verde** | Tutto normale, o solo avvisi informativi (ad esempio, apparecchio in test) |
| ⬜ **Grigio** | Stato sconosciuto: nessun dato dalla centrale, o è appena stato inviato un Reset |

## Tutto normale

Senza eventi, lo schermo resta verde e mostra il nome dell'impianto e il testo **Apparecchio normalizzato**.

![Apparecchio normalizzato](img/main-normal.png)
<!-- CAPTURA: reemplazar img/main-normal.png por foto real en estado normal -->

## Barre di avviso

Ogni barra mostra un'icona, il nome della linea o dell'ingresso in grassetto e, sotto, lo stato. Le barre sono ordinate per gravità (rosso, arancione, giallo, verde) e, all'interno di ogni colore, per nome. Se non ci stanno tutte, scorri l'elenco verso l'alto.

![Schermata con guasti](img/main-falla.png)
<!-- CAPTURA: reemplazar img/main-falla.png por foto real con fallas -->

Compaiono solo le linee e gli ingressi **abilitati** che **non** sono in stato normale.

### Stati delle linee di rilevazione

| Colore | Stato |
|---|---|
| Rosso | Allarme, allarme tecnico, furto, porta aperta, presenza, temperatura, bassa pressione bombola / rete, interruzione di fornitura, evacuazione |
| Arancione | Preallarme |
| Giallo | Linea aperta, linea in corto, esclusa |

### Stati degli ingressi

| Colore | Stato |
|---|---|
| Rosso | Allarme, allarme tecnico, pulsante di scarica manuale (PDM), abort |
| Giallo | Guasto, escluso |

### Stato generale dell'apparecchio

Oltre a linee e ingressi, compaiono barre per problemi dell'apparecchio stesso:

| Barra | Colore | Significa |
|---|---|---|
| Guasto - Disconnessione | Giallo | Un elemento è disconnesso |
| Guasto - Dispersione a terra | Giallo | È stata rilevata una dispersione a terra nel cablaggio |
| Batteria - Guasto NN% | Giallo | Batteria con problema; mostra la carica |
| Alimentazione - Guasto | Giallo | Manca l'alimentazione principale |
| Rete - Guasto | Giallo | La centrale ha perso la connessione di rete |
| M_I1, M_I2, M_O1, M_O2 - Disconnessione | Giallo | Un modulo di espansione non risponde (solo apparecchi modulari) |
| Estinzione | Rosso | L'estinzione è stata attivata |
| Apparecchio in test | Verde | La centrale è in modalità test |

## Nessuna connessione con la centrale

Se il display smette di ricevere dati dalla centrale per alcuni secondi, in alto compare la barra gialla **Nessuna connessione con la centrale** e lo sfondo diventa grigio.

![Nessuna connessione con la centrale](img/main-sin-conexion.png)
<!-- CAPTURA: reemplazar img/main-sin-conexion.png por foto real -->

Il display si ricollega da solo quando la centrale risponde di nuovo e ricarica i dati. Se la barra non scompare, vedi [Risoluzione dei problemi](10-problemas.md#nessuna-connessione-con-la-centrale).

!!! danger "Importante"
    Finché è mostrato **Nessuna connessione con la centrale**, il display **non** riflette lo stato reale del sistema. Controlla direttamente il pannello CDI.
