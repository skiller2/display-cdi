---
title: Primi passi
orden: '01'
---

# Primi passi

## Accensione

All'accensione, il display mostra una schermata iniziale con una barra di avanzamento mentre si collega alla centrale e carica i dati:

1. **Connessione alla centrale...**: attende la prima risposta della centrale.
2. **Caricamento stato...**: stato generale del sistema.
3. **Caricamento linee e ingressi...**: nomi e stato di ogni linea e ingresso.
4. **Caricamento utenti...**: utenti abilitati a inserire codici.

![Schermata iniziale](img/splash.png)
<!-- CAPTURA: reemplazar img/splash.png por foto real (incluye el logo, que no aparece en la imagen generada) -->

Al termine passa da solo alla [schermata principale](02-pantalla-principal.md).

!!! tip "Un allarme non resta mai nascosto"
    Se durante l'avvio arriva un allarme o una estinzione, la schermata iniziale viene interrotta e lo stato viene mostrato subito. Il caricamento degli altri dati prosegue in background.

## Uso del touchscreen

- **Toccare**: un tocco breve con la punta del dito. Non serve premere forte.
- **Scorrere**: le liste lunghe (avvisi, moduli di configurazione) scorrono trascinando verso l'alto o verso il basso.
- **Scrivere**: toccando un campo di testo compare una tastiera sullo schermo.
- **Tornare indietro**: nelle schermate di configurazione, **Chiudi** o **Indietro** riporta alla schermata precedente.

## Schermo spento (risparmio energetico)

Se nessuno tocca il display per un po', la retroilluminazione si spegne. L'apparecchio **continua a funzionare** normalmente: la centrale continua a sorvegliare e il display continua a ricevere eventi.

Per riaccenderlo, tocca lo schermo in un punto qualsiasi.

!!! warning "Risveglia lo schermo in una zona vuota"
    Il tocco che accende lo schermo conta anche come tocco normale. Per non premere un pulsante per errore, tocca al centro dello schermo, lontano dai pulsanti in alto.

## Codici di accesso (PIN)

Le azioni che modificano qualcosa nel sistema richiedono un codice:

| Livello | Può |
|---|---|
| **Livello 1** | Resettare ed eseguire test |
| **Livello 2** | Tutto quanto sopra ed entrare in Impostazioni |

Accettare un evento (**ACK**) non richiede il codice.

Gli utenti e i loro codici si gestiscono da [Codici di accesso](06-usuarios.md). Se non conosci il tuo codice, chiedilo al responsabile dell'impianto.

### Come inserire il codice

1. Tocca il pulsante dell'azione (ad esempio, Reset). Compare il tastierino numerico.
2. Scegli il tuo utente dall'elenco a discesa in alto.
3. Scrivi il codice con i numeri. Ogni numero appare come un punto.
4. Tocca **✔** per confermare.

![Tastierino del codice](img/pin.png)
<!-- CAPTURA: reemplazar img/pin.png por foto real del teclado PIN -->

- **⌫** cancella l'ultimo numero.
- **✕** (in alto a destra) annulla e chiude il tastierino.

Se il codice è errato, o l'utente non ha il livello necessario, il bordo del campo lampeggia in rosso e il codice viene cancellato per riprovare.

![Codice errato](img/pin-error.png)
<!-- CAPTURA: reemplazar img/pin-error.png por foto real con el borde rojo -->
